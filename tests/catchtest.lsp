;; chatch block compiler test
(defun catch-block-test1 ()
  (catch 'out
    (block bb
      (return-from bb 123)
      456)))

(defun catch-block-test2 ()
  (catch 'out
    (block bb
      (throw 'out 789)
      456)))

(defun catch-block-test3 ()
  (block aa
    (catch 'out
      (block bb
        (catch 'inner
          (return-from aa 999))))))

#|
> (load "./tests/catchtest.o")
T
> (catch-block-test1)
123
> (catch-block-test2)
789
> (catch-block-test3)
999
> 
|#