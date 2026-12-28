
(defmodule csv
    (defpublic read-csv (s)
        (let ((line (read-line s nil 'eof)))
           (cond ((eq line 'eof) 'eof)
                 (t (read-csv1 s (convert line <list>) nil nil nil)))))

    ;; WORD and ANS accumulate characters and fields in reverse order.
    (defun read-csv1 (s ls word ans state)
        (cond ((eq state 'quoted)
               (cond ((null ls)
                      (let ((line (read-line s nil 'eof)))
                         (if (eq line 'eof)
                             (error "Unterminated CSV field" nil)
                             (read-csv1 s (convert line <list>)
                                        (cons #\newline word) ans state))))
                     ((char= (car ls) #\")
                      (if (and (cdr ls) (char= (car (cdr ls)) #\"))
                          (read-csv1 s (cdr (cdr ls)) (cons #\" word) ans state)
                          (read-csv1 s (cdr ls) word ans 'closed)))
                     (t (read-csv1 s (cdr ls) (cons (car ls) word) ans state))))
              ((or (null ls) (and (null (cdr ls)) (char= (car ls) #\return)))
               (if (or word ans state)
                   (reverse (cons (field-value word state) ans))
                   nil))
              ((char= (car ls) #\,)
               (read-csv1 s (cdr ls) nil (cons (field-value word state) ans) nil))
              ((and (char= (car ls) #\space) (or (null word) state))
               (read-csv1 s (cdr ls) word ans state))
              ((eq state 'closed) (error "Unexpected character after CSV quote" (car ls)))
              ((and (null word) (char= (car ls) #\"))
               (read-csv1 s (cdr ls) nil ans 'quoted))
              (t (read-csv1 s (cdr ls) (cons (car ls) word) ans nil))))

    (defun field-value (word state)
        (cond ((eq state 'closed) (convert-to-string (reverse word)))
              ((and word (char= (car word) #\space)) (field-value (cdr word) state))
              (t (convert-to-atom (reverse word)))))

    (defpublic parse-csv (s)
        (parse-csv1 s nil))

    (defun parse-csv1 (s ans)
        (let ((line (read-csv s)))
           (if (eq line 'eof)
               (reverse ans)
               (parse-csv1 s (cons line ans)))))
    
    ;;convert to char-list to each atom
    (defun convert-to-atom (ls)
        (cond ((null ls) "")
              ((integer-list-p ls) (convert-to-integer ls))
              ((float-list-p ls) (convert-to-float ls))
              (t (convert-to-symbol ls))))
    ;; convert char-list to string
    (defun convert-to-string (ls)
        (if (null ls)
            ""
            (string-append (create-string 1 (car ls)) (convert-to-string (cdr ls)))))

    ;;convert char-list to symbol
    (defun convert-to-symbol (ls)
        (convert (convert-to-string ls) <symbol>))
    
    ;;convert char-list to integer
    (defun convert-to-integer (ls)
        (convert (convert-to-string ls) <integer>))

    ;;convert char-list to float-number
    (defun convert-to-float (ls)
        (parse-number (convert-to-string ls)))

    ;;when char-list express integer-type return t, else return nil
    (defun integer-list-p (ls)
        (cond ((null ls) nil)
              ((char= (car ls) #\+) (integer-list-p1 (cdr ls)))
              ((char= (car ls) #\-) (integer-list-p1 (cdr ls)))
              (t (integer-list-p1 ls))))

    (defun integer-list-p1 (ls)
        (cond ((null ls) nil)
              ((and (number-char-p (car ls)) (null (cdr ls))) t)
              ((not (number-char-p (car ls))) nil)
              (t (integer-list-p1 (cdr ls)))))

    ;; A signed decimal or a number with an exponent.
    (defun float-list-p (ls)
        (if (or (char= (car ls) #\+) (char= (car ls) #\-))
            (float-list-p1 (cdr ls))
            (float-list-p1 ls)))

    (defun skip-digits (ls)
        (if (and ls (number-char-p (car ls)))
            (skip-digits (cdr ls))
            ls))

    (defun exponent-p (ls)
        (and ls (or (char= (car ls) #\e) (char= (car ls) #\E))
             (integer-list-p (cdr ls))))

    (defun float-list-p1 (ls)
        (and ls (number-char-p (car ls))
             (let ((rest (skip-digits ls)))
                (cond ((null rest) nil)
                      ((char= (car rest) #\.)
                       (and (cdr rest) (number-char-p (car (cdr rest)))
                            (let ((tail (skip-digits (cdr rest))))
                               (or (null tail) (exponent-p tail)))))
                      (t (exponent-p rest))))))

    (defun number-char-p (x)
        (and (char>= x #\0) (char<= x #\9)))
)
