# Cross

`cross` reads a Lisp source file and lists functions, global variables and
dynamic variables. Each row starts with a name, followed by the functions
that call it or refer to it.

## Example

Save the following source as `sample.lsp` in the current directory.

```lisp
(defglobal base 10)
(defdynamic offset 2)

(defun value ()
  (+ base (dynamic offset)))

(defun total ()
  (+ (value) (dynamic offset)))
```

Run the following commands in the REPL.

```
> (import "cross")
T
> (cross "sample.lsp")
---Function called-by---
(VALUE TOTAL)
(TOTAL)
---Global-var referrd-by---
(BASE VALUE)
---Dynamic-var refferd-by---
(OFFSET VALUE TOTAL)
T
```
