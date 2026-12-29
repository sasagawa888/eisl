(c-include "<unistd.h>")

(defun sleep (delay-seconds)
  (if (and (fixnump delay-seconds) (>= delay-seconds 0))
      (c-lang "res = Fmakeint(sleep(Fgetint(DELAY_SECONDS)));")
      (error "sleep: expected a non-negative fixnum" delay-seconds)))

(defun usleep (delay-micro-seconds)
  (if (and (fixnump delay-micro-seconds) (>= delay-micro-seconds 0))
      (c-lang "res = Fmakeint(usleep(Fgetint(DELAY_MICRO_SECONDS)));")
      (error "usleep: expected a non-negative fixnum" delay-micro-seconds)))

(defun core-count ()
  (c-lang "res = Fmakeint(sysconf(_SC_NPROCESSORS_CONF));"))
