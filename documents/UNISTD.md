# Unistd

This library wraps Unix functions declared in `<unistd.h>`.

## Usage

Compile the library before importing it. From the EISL source directory, run:

```sh
make library/unistd.o
sudo make install
```

Then start EISL and load the compiled library:

```lisp
(import "unistd")
```

## Functions

Both delay functions require a non-negative EISL fixnum. They signal an
error for negative values, larger integer representations and non-integers.

### `(sleep seconds)`

Waits for the requested number of seconds. Returns zero on completion or
the number of whole seconds remaining if a signal handler interrupts the wait.

### `(usleep micro-seconds)`

Waits for the requested number of microseconds. Returns zero on success
or -1 on failure, including interruption by a signal handler.

### `(core-count)`

Returns the number of logical processors configured on the system, as
reported by `sysconf(_SC_NPROCESSORS_CONF)`. This may differ from the
number of physical cores or processors available to the current process.
