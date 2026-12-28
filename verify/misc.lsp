(import "test")
(import "unistd")
;;;
;;;  Miscellaneous
;;;

($ap 1 "Miscellaneous")

;;;
;;; (IDENTITY obj) --> <object>
;;;
($ap 2 "identity" P.120)
($test (let ((x '(a b c))) (eql (identity x) x)) t)
;;;
($argc identity 1 0 0)
;;;
($test (let ((x "abc")) (eql (identity x) x)) t)
($test (let ((x #(a b c))) (eql (identity x) x)) t)

;;;
;;; (GET-UNIVERSAL-TIME) --> <integer>
;;;
($ap 2 "get-universal-time" P.120)
;;;
($argc get-universal-time 0 0 0)
;;;
($test (let ((time (get-universal-time))) (and (integerp time) (< 0 time))) t)
($test (let ((t1 (get-universal-time))
             (dummy (sleep 2))
             (t2 (get-universal-time)))
         (< t1 t2))
       t)

;;;
;;; (GET-INTERNAL-RUN-TIME) --> <integer>
;;;
($ap 2 "get-internal-run-time" P.121)
;;;
($argc get-internal-run-time 0 0 0)
;;;
($test (let ((time (get-internal-run-time))) (and (integerp time) (< 0 time))) t)
($test (let ((t1 (get-internal-run-time))
       (dummy (sleep 1))  
       (t2 (get-internal-run-time)))
   (< t1 t2))
 t)

;;;
;;; (GET-INTERNAL-REAL-TIME) --> <integer>
;;;
($ap 2 "get-internal-real-time" P.121)
;;;
($argc get-internal-real-time 0 0 0)
;;;
($test (let ((time (get-internal-real-time))) (and (integerp time) (< 0 time))) t)
($test (let ((t1 (get-internal-real-time))
       (dummy (sleep 1))
       (t2 (get-internal-real-time)))
   (< t1 t2))
 t)

;;;
;;; (internal-time-units-per-second) --> <integer>
;;;
($ap 2 "internal-time-units-per-second" P.121)
;;;
($argc internal-time-units-per-second 0 0 0)
;;;
($test (< 0 (internal-time-units-per-second)) t)

;;; Removing selected functions must allow tracing them again.
(defun trace-first (x) x)
(defun trace-second (x) x)
(defun trace-third (x) x)
(trace trace-first)
(untrace trace-first)
($test (trace) nil)
(trace trace-first trace-second trace-third)
(untrace trace-first trace-third)
($test (trace) (trace-second))
(untrace)
($test (trace) nil)

;;; Random bounds and seeds must be fixnums.
($test (random 1) 0)
($test (set-random 0) 0)
($test (set-random 999999999) 999999999)
($test (let ((n (random 999999999)))
          (and (fixnump n) (<= 0 n) (< n 999999999))) t)
($test (progn
          (set-random 42)
          (let ((first (list (random 1000) (random-real))))
             (set-random 42)
             (equal first (list (random 1000) (random-real))))) t)
($error (random 0) <program-error>)
($error (random -1) <program-error>)
($error (set-random -1) <program-error>)
($error (random 'x) <domain-error>)
($error (set-random 'x) <domain-error>)
($error (random 1.5) <program-error>)
($error (set-random 1.5) <program-error>)
($error (random 1000000000) <program-error>)
($error (set-random 1000000000) <program-error>)
($error (random 1000000000000000000) <program-error>)
($error (set-random 1000000000000000000) <program-error>)

($finish-tests)
