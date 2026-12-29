;; Load this file or its compiled object and call (test-dynamic-let-gc).
(defdynamic *gc-a* 10)
(defdynamic *gc-b* 20)
(defdynamic *gc-c* nil)
(defdynamic *gc-d* nil)

(defun test-dynamic-let-gc ()
  (and
    ;; Later initializers must not cause earlier results to be collected.
    (dynamic-let ((*gc-a* (list 11 12))
                  (*gc-b* (list 21 22))
                  (*gc-c* (list 31 32))
                  (*gc-d* (progn (gbc) (dynamic *gc-a*))))
      (gbc)
      (and (equal (dynamic *gc-a*) '(11 12))
           (equal (dynamic *gc-b*) '(21 22))
           (equal (dynamic *gc-c*) '(31 32))
           (= (dynamic *gc-d*) 10)))
    ;; An inner binding must not overwrite a pending outer value.
    (dynamic-let ((*gc-a* (list 1 2))
                  (*gc-b* (dynamic-let ((*gc-a* 99)) (dynamic *gc-a*))))
      (and (equal (dynamic *gc-a*) '(1 2))
           (= (dynamic *gc-b*) 99)))
    (= (catch 'done
         (dynamic-let ((*gc-a* (list 1))
                       (*gc-b* (throw 'done 5)))
           (dynamic *gc-b*)))
       5)
    (= (dynamic *gc-a*) 10)
    (= (dynamic *gc-b*) 20)))
