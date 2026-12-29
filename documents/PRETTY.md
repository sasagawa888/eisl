# Pretty-Printer

## Usage

```lisp
(import "pretty")
(pretty-print sexp)
```

`pretty-print` writes an S-expression to standard output. Quote a form to
print the code itself. For example, `(pretty-print (+ 1 2))` prints `3`,
while `(pretty-print '(+ 1 2))` prints `(+ 1 2)`.

## Examples

Run `(import "pretty")` once before trying these examples. The output
blocks show only what the printer writes, omitting any REPL return value.

### Short forms and quoted data

Short lists usually fit on one line. Use `~%` to start a new line after
a form that prints without a trailing newline. The second call below
prints a list that includes the quote itself.

```lisp
(pretty-print '(+ 1 2))
(format (standard-output) "~%")
(pretty-print ''(red green blue))
```

Output

```text
(+ 1 2)
'(RED GREEN BLUE)
```

### A function with a conditional

The printer indents the function body and puts each branch of the
`if` on its own line. The outer quote prevents the definition from taking effect.

```lisp
(pretty-print '(defun fact (n) (if (= n 0) 1 (* n (fact (- n 1))))))
```

Output

```text
(DEFUN FACT (N)
    (IF (= N 0)
        1
        (* N (FACT (- N 1))) ))
```

### Long arguments

The printer can split a call across lines even when the whole form
fits within 100 columns. Here the combined estimated size of the
arguments reaches the 60-character threshold, so the printer aligns
the second string with the first.

```lisp
(pretty-print '(list "first argument with a long string" "second argument with a long string"))
```

Output

```text
(LIST "first argument with a long string"
      "second argument with a long string")
```

### Local bindings

For a `let` form, the printer aligns the bindings and indents the body
on the next line.

```lisp
(pretty-print '(let ((x 2) (y 3)) (+ x y)))
```

Output

```text
(LET ((X 2)
      (Y 3) )
   (+ X Y))
```
