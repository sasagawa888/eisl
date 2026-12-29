;; Load either the source or the compiled file, then run tests/compiler-order-check.lsp.
(defun ordered-cons ()
  (let ((n 0))
    (cons (setq n (+ n 1)) (setq n (+ n 1)))))

(defun protected-cons ()
  (cons (list 1 2) (progn (gbc) (list 3))))

(defun throw-value (x)
  (throw 'destination x))

(defun compiled-catch (x)
  (catch 'destination (throw-value x)))

(defun throw-from-cons ()
  (cons (list 1) (throw-value '(a b))))

(defun throw-to-caller ()
  (throw 'caller 42))

(defglobal cleanup-count 0)

(defun throw-with-cleanup ()
  (unwind-protect (throw-value 7)
    (setq cleanup-count (+ cleanup-count 1))))

(defun leave-inner-catch ()
  (catch 'destination (throw-to-caller)))
