# Prolog interpreter in Easy-ISLisp

## Start a session

From the EISL prompt in the project root, enter these two forms.

```lisp
(load "./example/prolog.lsp")
(prolog)
```

At the `-?` prompt, enter one goal per line as an S-expression.
Omit the Lisp quote and the trailing period. Variables start with
`_`, and a single `_` is an anonymous variable.

## Facts, rules and queries

```text
-? (assert (human alice))
YES
-? (assert (human bob))
YES
-? (assert ((mortal _x) (human _x)))
YES
-? (mortal alice)
YES
-? (human carol)
NO
```

A rule is a list whose first element is the head. The remaining
elements are goals that must succeed in order. The rule above says
that every human is mortal.

Enter `(human _who)` to find a solution. When the interpreter displays
`_WHO = ALICE`, type `;` and press Enter to try the next solution.
At `_WHO = BOB`, press Enter or type `.` followed by Enter to accept.
If there are no more solutions, requesting another one returns `NO`.

Enter `(halt)` to clear the session's facts and rules and return to EISL.

## Built-in predicates

| Goal | Effect |
|---|---|
| `(assert clause)` | Add a fact or rule to the database. |
| `(listing)`, `(listing human)` | Display all clauses or those for a named predicate. |
| `(consult "file")` | Read and execute Prolog goals from a file, keeping existing clauses. |
| `(reconsult "file")` | Clear all user-defined clauses before reading the file. |
| `(= x y)` | Unify two terms. |
| `(is x expr)` | Evaluate an ISLisp expression and unify its value with `x`. For example, `(is _n (+ 2 3))` gives `_N = 5`. |
| `(== x y)`, `(/= x y)` | Test numbers for equality or inequality. |
| `(> x y)`, `(>= x y)`, `(< x y)`, `(<= x y)` | Compare numbers. |
| `(true)`, `(fail)` | Always succeed or always fail. |
| `(write x)` | Print the argument list. For example, `(write hello)` prints `(HELLO)`. |
| `(nl)` | Print a newline. |
| `(trace)`, `(notrace)` | Enable or disable tracing. |
| `(ask)` | Display query bindings and ask whether to continue. The interpreter appends this goal automatically. |
| `(halt)` | Clear the database and end the session. |

Files for `consult` and `reconsult` contain goals such as
`(assert (human alice))`. Only consult trusted files because `is`
can evaluate ISLisp code.

## Calling from ISLisp

The `peisl` module exports only `prolog`. Use `assert` at the `-?`
prompt. The Lisp functions `assert`, `-?` and `~?` used in
`example/prolog-test.lsp` are unavailable through this module.
