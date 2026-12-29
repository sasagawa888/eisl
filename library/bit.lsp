;; bitwise library
;; compile before use


(defun logand (x y)
    (c-lang "res = INT_FLAG | ((INT_MASK & X) & (INT_MASK & Y));"))

(defun logior (x y)
    (c-lang "res = INT_FLAG | ((INT_MASK & X) | (INT_MASK & Y));"))
  
(defun logxor (x y)
    (c-lang "res = INT_FLAG | ((INT_MASK & X) ^ (INT_MASK & Y));"))


(defun lognot (x)
    (c-lang "res = INT_FLAG | ~~(INT_MASK & X);"))


(defun logtest (x y)
    (c-lang "int z; z = ((INT_MASK & X) & (INT_MASK & Y));")
    (c-lang "if(z==0) res=NIL; else res = T;"))

;;bit test
(defun logbitp (n m)
  (if (>= n 0)
      (c-lang "int x; x = (INT_MASK & M) >> (INT_MASK & N);
               if(x % 2 == 1) res = T; else res = NIL;")
      (error "logbitp: not positive" n)))

(defun logcount (n)
    (if (>= n 0)
        (c-lang "int x,i; x = (INT_MASK & N); i = 0;
                 while(x != 0){
                    if(x % 2 == 1) i++;
                    x = x >> 1;
                 }
                 res = INT_FLAG | i;")
        (c-lang "int x,i; x = (INT_MASK & N); i = 0;
                 while(x != 0){
                    if(x % 2 == 0) i++;
                    x = x >> 1;
                 }
                 res = INT_FLAG | i;")))
  
;;bit shift
(defun ash (n m)
  (cond ((not (integerp n)) (error "ash: not an integer" n))
        ((not (integerp m)) (error "ash: not an integer" m))
        ((or (= n 0) (= m 0)) n)
        ((> m 0) (* n (expt 2 m)))
        (t
         ;; Floor division preserves the sign. Further shifts leave 0 and -1 unchanged.
         (while (and (< m 0) (/= n 0) (/= n -1))
           (setq n (div n 2))
           (setq m (+ m 1)))
         n)))
