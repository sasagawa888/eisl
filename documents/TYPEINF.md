# Type Inference

EISL infers types from the way a program uses its values. The compiler can
warn about inconsistent uses and sometimes generate faster code. Inference
is partial. A parameter may still have the general type `<object>` after
analysis, and a program that compiles without warnings can still encounter
a type error at run time.

## How Prolog inspired the design

Kenichi Sasagawa adapted the structure of the Prolog interpreter in Peter
Norvig's *Paradigms of Artificial Intelligence Programming* to type inference
in ISLisp. The key idea is to treat each expression as a goal. Solving a
goal can tell us more about a variable, and the next goal can use that
information.

In [the compiler](../library/compiler.lsp), `inference-defun` initially
assigns each parameter the class `<object>`. The function `inference`
analyzes one expression. Its companion `inference-all` uses `inference-all1`
to pass the resulting type environment from one expression to the next.
After a successful analysis, the compiler records the inferred parameter
classes and the result class of the last expression in `type-function`.

### Unification and the class hierarchy

The type environment is an association list that maps variables to classes.
EISL adapts Prolog's unification to the ISLisp class hierarchy. If `x` is
known to be a `<number>` and an operation requires an `<integer>`, `unify`
can narrow the binding because `<integer>` is a subclass of `<number>`.
A later requirement for a `<number>` leaves the more specific binding intact.

The following lists illustrate how the environment grows. Class names stand
for class objects.

```lisp
((x . <object>))
((x . <number>)  (x . <object>))
((x . <integer>) (x . <number>) (x . <object>))
```

Each refinement adds a binding at the front. Lookup finds the newest binding
first. The previous environment remains available if a trial fails.

### Backtracking and its limits

Consider this example from the original design.

```lisp
(defun add-suffix (x)
    (length x)
    (string-append x "!"))
```

The call to `length` alone leaves several possibilities for `x`, including
a list, a vector, and a string. If the inference engine tentatively chooses
a list, the call to `string-append` rules out that choice. The original
design used this example to explain why the engine should be able to return
to an earlier environment and try another possibility.

The current implementation tries alternatives **within a single call**.
For a built-in function with several signatures, `inference` calls
`inference-arg` with the same starting environment for each candidate.
It accepts the first match and warns of a type mismatch if none match.
Once analysis moves on to the next expression, `inference-all1` does not
revisit an earlier choice. As a result, the compiler issues this warning
for the example above.

```text
warning ADD-SUFFIX subr type mismatch (STRING-APPEND X "!")
```

The compiled call `(add-suffix "hello")` still returns `"hello!"`. In this
case the warning reflects a limitation of the search. A string satisfies
both calls.

For the original design notes, see Kenichi Sasagawa's
[Building a Type Inference Engine for ISLisp](https://qiita.com/sym_num/items/ba3608abebf5c12385c5)
(in Japanese, June 2017, updated January 2018).

## Concrete Example

In the following function, `x` could be a list in both calls. The conflict
comes from the second argument to `append`, which is a string.

```lisp
(defun test1 (x)
  (length x)
  (append x "asdf"))

```
When compiled, the type inference engine is activated to deduce types. It identifies inconsistencies and displays warnings.

```
> (compile-file "./tests/infer.lsp")
type inference
warning TEST1 subr type mismatch (APPEND X "asdf")
initialize
pass1
pass2
compiling TEST1 
finalize
invoke CC
T
> 

```

## Optimization
The following code is the Takeuchi function. Since there are no logical inconsistencies, the type inference engine does not issue any warnings.

```lisp
(defun tarai (x y z)
    (if (<= x y)
        y
          (tarai (tarai (- x 1) y z)
                 (tarai (- y 1) z x)
                 (tarai (- z 1) x y))))

```
The Takeuchi function performs an extremely large number of recursive calculations, so its practical computable range is limited to small integers. However, the compiler cannot determine this analytically. Therefore, type information can be added as follows.

```lisp
(defun tarai (x y z)
    (the <fixnum> x)(the <fixnum> y)(the <fixnum> z)
    (if (<= x y)
        y
          (tarai (tarai (- x 1) y z)
                 (tarai (- y 1) z x)
                 (tarai (- z 1) x y))))

```

### Benchmark

Performance was compared to SBCL, which is a popular Common Lisp compiler.
SBCL processes type declarations to speed it up.

```lisp
(declaim (ftype (function (fixnum fixnum fixnum) fixnum) tarai))
(defun tarai(x y z)
  (declare (optimize (speed 3) (debug 0) (safety 0))
    (type fixnum x)(type fixnum y)(type fixnum z))
  (if (<= x y)
      y
      (tarai (tarai (- x 1) y z)
             (tarai (- y 1) z x)
             (tarai (- z 1) x y))))

* (time (tarai 12 6 0))

Evaluation took:
  0.028 seconds of real time
  0.031250 seconds of total run time (0.031250 user, 0.000000 system)
  110.71% CPU
  79,247,451 processor cycles
  0 bytes consed

12
```

```lisp
> (load "./tests/infer.o")
T
> (time (tarai 12 6 0))
Elapsed Time(second)=0.031228
<undef>
> 
```

## Embedded C Code
Using c-lang, it is possible to embed C code within function definitions. In this case, type information for the output can be provided. This allows type inference to be performed even for functions that include embedded C code.

```lisp
(defun baz ()
    (c-lang "res = Fmakeint(2);")
    (c-return <fixnum>))

(defun uoo (x)
    (append x (baz)))

> (compile-file "./tests/infer.lsp")
type inference
warning UOO subr type mismatch (APPEND X (BAZ))
initialize
pass1
pass2
compiling BAZ 
compiling UOO 
finalize
invoke CC
T

```