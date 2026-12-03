;; from Maemura 

(defun v1 () (let ((v 0)) (catch 'k (setq v 1) (throw 'k nil)) v))
(defun v2 (x) (block b (setq x (+ x 1)) (return-from b nil)) x)
(defun v5 (n) (let ((s 0)) (for ((i 0 (+ i 1))) ((= i n) s) (catch 'k5 (setq s (+ s i)) (throw 'k5 nil)))))

#| 
> (load "./tests/maemura.o")
T
> (v1)
1
> (v2 5)
6
> (v5 10)
45
|#


(defun w1 (n)
  (let ((i 0) (j 0) (s nil))
    (while (< i n)
      (if (> i 100) (+ s 1))   ; ここで推論が失敗する
      (setq j i)
      (setq i (+ j 1)))
    i))