# Garbage collection

Easy-ISLisp uses a non-moving mark-and-sweep collector. The thread that
calls `gbc()` runs the collection synchronously. Live Lisp cells keep their
addresses. The digits of large integers are stored separately and can move
during collection.

## Running and tracing a collection

The following forms are Easy-ISLisp extensions. Each returns `T` on success.

| Form | Effect |
| --- | --- |
| `(gbc)` | Run a collection immediately. |
| `(gbc t)` | Enable messages at the start and end of each collection. |
| `(gbc nil)` | Disable those messages. Automatic collection remains enabled. |

For example, try these forms at the REPL. The list remains accessible
through the local variable `xs` across the collection.

```lisp
(gbc t)
(let ((xs (list 1 2 3)))
  (gbc)
  (elt xs 2))  ; returns 3
(gbc nil)
```

The `enter M&S-GC` and `exit M&S-GC` messages show the free-cell count
before and after collection. In multithreaded mode, the count is for
thread 0 only.

## When automatic collection runs

The heap is an array of cells. The default size is 20 million cells.
Use `-m N` to select the heap size in millions of cells before allocation.
For example, `eisl -m 10` starts with 10 million cells. Values outside
the range 10 through 20 fall back to the default.

At each call to `check_gbc(th)`, either condition triggers collection:

- The calling thread has fewer than `FREESIZE` free cells (currently 1,000,000).
- The allocation position in the bignum digit array reaches or exceeds
  `big_gc_limit`. This limit is recalculated after compaction.

For compiled `for` loops, [the compiler](../library/compiler.lsp) emits
a check before loop initialisation and at the start of each iteration.
A program can still exhaust the free list between checks.

## How collection works

The implementation is in [gbc.c](../gbc.c), primarily in `gbc_sequence()`.

### 1. Mark reachable cells

The collector starts from roots including the symbol table, local and
dynamic environments, Lisp stacks, protected temporary values, streams
and error handlers. It follows references according to each cell's type.
An explicit stack keeps marking a long list from exhausting the C call stack.

Compiled Lisp code can hold a live cell address in a C variable. The
collector saves registers and scans the calling thread's C stack for
integers that look like cell addresses. This conservative scan can keep
an otherwise unreachable cell alive.

### 2. Compact bignum digits

Marking records the addresses of live bignum cells. In
[bignum.c](../bignum.c), `big_compact()` packs their digits toward the
start of the `bigcell` array, preserving shared digits and updating the
pointers in the cells.

### 3. Sweep the heap

The collector scans all cells up to `cell_size`. It clears the marks on
live cells and returns unmarked cells to the free lists. In single-threaded
mode it rebuilds one free list. In multithreaded mode it distributes free
cells among the threads in round-robin order. Creating and closing the
worker pool both trigger collection in [parallel.c](../parallel.c).
