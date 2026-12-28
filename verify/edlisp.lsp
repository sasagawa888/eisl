(import "test")
(load "example/edlisp.lsp")

($test (eval* '(cond) nil) nil)
($test (eval* '(cond ((= 1 2) 11) (t 22)) nil) 22)
($test (eval* '(cond (nil 1)) nil) nil)
($test (eval* '(cond ((+ 1 2))) nil) 3)
($test (eval* '(let ((x 0)) (cond ((setq x (+ x 1)))) x) nil) 1)
($test (eval* '(let ((x 0)) (setq x 42)) nil) 42)

(eval* '(defglobal x (+ 1 2)) nil)
($test (eval* 'x nil) 3)
($test (eval* '(setq x (+ x 1)) nil) 4)
($test (eval* 'x nil) 4)
(eval* '(defun square (n) (* n n)) nil)
($test (eval* '(funcall (function square) (+ x 1)) nil) 25)
($test (eval* '(funcall (function +) x (+ 1 2)) nil) 7)

;;; Invalid calls must not run the body or prevent subsequent input.
(eval* '(defglobal calls 0) nil)
(eval* '(defun count-call (n) (setq calls (+ calls 1))) nil)
(let ((s (create-string-input-stream
          "(defdynamic x (+ 3 4)) (count-call) (count-call 1 2)
           (setq x (dynamic x)) (quit)")))
  (with-standard-input s (islisp))
  (close s))
($test (eval* 'calls nil) 0)
($test (eval* 'x nil) 7)
($test (eval* '(dynamic x) nil) 7)

($finish-tests)
