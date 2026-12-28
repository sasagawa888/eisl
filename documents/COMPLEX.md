# Complex numbers

The complex number library was written by Makoto Hiroi.

## Usage

```lisp
(import "complex")
(defglobal x (complex 3 4))
(defglobal y (complex 1 -2))
```

## Construction and inspection

- `(complex a b)` creates a complex number a + bi and converts both parts to floats.
- `(realpart z)` and `(imagpart z)` return the real and imaginary parts.
- `(cprint z)` prints both parts as `#C(real imaginary)` followed by a newline.
- `(conj z)` returns the complex conjugate.
- `(cabs z)` returns the magnitude.
- `(carg z)` returns the argument in radians.

## Arithmetic

The following examples use the values of `x` and `y` defined above.
The comments show the printed output or the numeric result.

```lisp
(cprint x)           ; #C(3.0 4.0)
(cprint (conj x))    ; #C(3.0 -4.0)
(cabs x)             ; 5.0
(cprint (cadd x y))  ; #C(4.0 2.0)
(cprint (csub x y))  ; #C(2.0 6.0)
(cprint (cmul x y))  ; #C(11.0 -2.0)
(cprint (cdiv x y))  ; #C(-1.0 2.0)
```

## Other complex functions

| Call | Result |
| --- | --- |
| `(cexp z)` | Exponential |
| `(clog z)` | Natural logarithm |
| `(cpow x y)` | x raised to the power y |
| `(csqrt z)` | Square root |
| `(csin z)`, `(ccos z)`, `(ctan z)` | Sine, cosine, tangent |
| `(casin z)`, `(cacos z)`, `(catan z)` | Inverse sine, cosine, tangent |
| `(csinh z)`, `(ccosh z)`, `(ctanh z)` | Hyperbolic sine, cosine, tangent |
