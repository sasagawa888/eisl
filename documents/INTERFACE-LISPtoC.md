# Interface between Lisp and C

## Overview
Easy-ISLisp's compiler translates ISLisp into C. You can embed C code in a Lisp source file to call C functions and access C variables.

## Simple example

Save this function in `half.lsp`. It accepts a small integer and divides it by two, rounding toward zero.

```lisp
(defun c-half (n)
  (c-lang "int x = N < 0 ? N : (N & INT_MASK);")
  (c-lang "res = fast_immediate(x / 2);"))
```

Compile the file and load the compiled module before calling the function.

```lisp
(compile-file "half.lsp")
(load "half.o")
(c-half 7)   ;; 3
(c-half -7)  ;; -3
(c-half 0)   ;; 0
```

### (c-lang str)

The compiler inserts the C statements in `str` into the generated C code. In the example, the Lisp parameter `n` appears as `N` in C. Assign the function's return value to `res` using Easy-ISLisp's object representation.

The compiler writes the string using `format`. Write `~~` in the string to emit a single `~` in C. For example, `(c-lang "int y = ~~x;")` generates `int y = ~x;`.

### Handling small integers

Easy-ISLisp stores small integers directly in a C `int`. The example assumes that `n` is a small integer. It does not check the argument type or handle heap-allocated integers.

- For a nonnegative small integer, Easy-ISLisp sets `INT_FLAG` (bit 30, counting from zero). Use `N & INT_MASK` to extract the low 30 bits.
- For a negative small integer, use `N` directly. Applying `INT_MASK` to `-1`, for example, gives `1073741823`.

To return a C integer within the small integer range, use `fast_immediate` from `fast.h`. It sets `INT_FLAG` for nonnegative values and leaves negative values unchanged. It does not check for overflow. Dividing a small integer by two keeps the result within range.

## Other extension functions

### (c-include str)

The compiler copies `str` directly after `#include`. Include the angle brackets in the string for a system header.

```lisp
(c-include "<stdio.h>")
```

This generates the following C directive.

```c
#include <stdio.h>
```

### (c-option str)

This is used to specify C compiler options. This is useful for specifying which libraries to link to the binary created when the generated C code is compiled to machine code.

```
(c-option "-lglut -lGLU -lGL -L/usr/local/include/")

```

The example above is from the beginning of the OpenGL library code.
