# Quaternions

## Usage

```lisp
(import "quaternion")
(defglobal x (quaternion 1 2 3 4))
(defglobal y (quaternion 5 6 7 8))
```

## Specification

- `(quaternion a b c d)` creates the quaternion a + bi + cj + dk.
- `(quaternionp x)` tests whether x is a quaternion.
- `(qprint x)` prints the four components followed by a newline.
- `(qabs x)` returns the Euclidean norm of the four components.
- `(qadd x y)` and `(qsub x y)` add and subtract component by component.
- `(qmul x y)` returns the Hamilton product xy. The order matters.
- `(qdiv x y)` is currently broken. The choice of left or right division is [pending](../TODO.md).
- `(inverse x)` returns the conjugate divided by the squared norm for nonzero x.
- `(conjugate x)` negates the three imaginary components.
- `(qeqlp x y)` returns T if all corresponding components are numerically equal, otherwise NIL.

## Examples

```lisp
(qprint (qadd x y))     ; #Q(6 8 10 12)
(qprint (qsub x y))     ; #Q(-4 -4 -4 -4)
(qprint (qmul x y))     ; #Q(-60 12 30 24)
(qprint (conjugate x))  ; #Q(1 -2 -3 -4)
```
