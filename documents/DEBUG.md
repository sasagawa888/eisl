# Debug

## trace

Use `trace` to display the arguments and return values of user-defined
functions. Indentation shows the depth of recursive calls.

```
> (defun fact (n) (if (= n 0) 1 (* n (fact (- n 1)))))
FACT
> (trace fact)
T
> (fact 3)
ENTERING: FACT (3)
 ENTERING: FACT (2)
  ENTERING: FACT (1)
   ENTERING: FACT (0)
   EXITING:  FACT 1
  EXITING:  FACT 1
 EXITING:  FACT 2
EXITING:  FACT 6
6
> (trace)
(FACT)
```

Use `(trace fn1 fn2 ...)` to trace several functions. With no arguments,
`(trace)` returns the list of functions currently being traced.

## untrace

Use `(untrace fn1 fn2 ...)` to stop tracing selected functions.
Use `(untrace)` to stop tracing all functions.

```
> (untrace fact)
T
> (trace)
NIL
> (fact 3)
6
```

## backtrace

`(backtrace)` displays a history of recently evaluated forms, including
the call to `backtrace` itself. The buffer holds 30 entries. Unused entries
appear as NIL. The example shows only the last five entries.

```
> (fact 5)
120
> (backtrace)
...
(FACT (- N 1))
(- N 1)
(IF (= N 0) 1 (* N (FACT (- N 1))))
(= N 0)
(BACKTRACE)
T
```

## break

`(break)` suspends evaluation and enters the debugger. Use `:a` to abort
the current evaluation and return to the REPL.

```
> (defun fact (n)
    (if (= n 0)
        (break)
        (* n (fact (- n 1)))))
FACT
> (fact 3)
break
debug mode ?(help)
>> n
0
>> :a
>
```

Use `:q` to leave the debugger and continue after a break.
In this example, `break` would return T and the multiplication by T
would signal an error.

## macroexpand-1

Use `macroexpand-1` to inspect one step of macro expansion.

```
> (defmacro when (x y) `(if ,x ,y))
WHEN
> (macroexpand-1 '(when (= 1 2) 3))
(IF (= 1 2) 3)
```

## Debugger

A break or an unhandled error in the REPL opens the debugger.
At the `>>` prompt, enter `?` for help or evaluate an expression.

```
> (break)
break
debug mode ?(help)
>> ?
?  help
:a abort
:b backtrace
:d dynamic environment
:e environment
:i identify examining symbol
:q quit
:r room
:s stepper ON/OFF
other S exps eval
>> :q
T
```

## Debugging C code

Build the local executable with debugging symbols and start GDB from
the project directory.

```sh
make -B eisl USE_GDB=1
EASY_ISLISP="$PWD" gdb ./eisl
```

At the EISL REPL, `(heapdump 0)` displays heap cells 0 through 10.
