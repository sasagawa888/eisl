# Gnuplot

Install gnuplot on Debian or Ubuntu.

```sh
sudo apt-get install gnuplot
```

## Build and run

From the EISL source directory, compile the plot library and start EISL.

```sh
make library/plot.o
EASY_ISLISP="$PWD" ./eisl
```

Setting `EASY_ISLISP` for this session makes `(import "plot")` use the
local `library/plot.o`. Otherwise, EISL may load an older installed copy.

## Functions

### `(open-plot)`
Start `gnuplot -persist` and open a pipe to it.

### `(send-plot str)`
Send one command to gnuplot through the pipe.

### `(close-plot)`
Close the pipe to gnuplot.

## Example

Enter the following forms at the EISL prompt. The final call to `(foo)`
plots the sine and cosine curves on the same axes.

```lisp
(import "plot")

(defun foo ()
    (open-plot)
    (send-plot "set title \"sin cos curve\"")
    (send-plot "set xlabel \"x\"")
    (send-plot "set ylabel \"y\"")
    (send-plot "set xtics 1")
    (send-plot "set ytics 0.5")
    (send-plot "plot sin(x),cos(x)")
    (close-plot))

(foo)
```
