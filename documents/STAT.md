# Stat
Stat library
under construction

# Usage
(import "stat")

# Spec

### (mean ls)
e.g. (mean '(1 2 3)) => 2

### (median ls)
For an even number of values, returns the mean of the two middle values after sorting.

e.g. (median '(1 2 3)) => 2

e.g. (median '(1 4 2 3)) => 2.5

### (mode ls)
Counts numerically equal values together. If several values tie, returns the smallest.

e.g. (mode '(2 3 1 2)) => 2

e.g. (mode '(1.0 2.0 2.0)) => 2.0

### (variance ls)
e.g. (variance '(1 2 3)) => 0.666667

### (sd ls)
standard deviation
e.g. (sd '(1 2 3)) => 0.816497

### (maximum ls)
Returns the largest element, or `*most-negative-float*` for an empty list.

e.g. (maximum '(1 2 3)) => 3

### (minimum ls)
Returns the smallest element, or `*most-positive-float*` for an empty list.

e.g. (minimum '(1 2 3)) => 1

### (standardize ls)
Subtracts the mean from each value and divides by the population standard
deviation. A zero standard deviation causes a division-by-zero error.

e.g. (standardize '(1 2 3)) => (-1.22474 0.0 1.22474)


### (large range-ls n)
Returns the element at zero-based index `n` in descending order.

e.g. (large '(2 3 1 6) 2) => 2

### (small range-ls n)
Returns the element at zero-based index `n` in ascending order.

e.g. (small '(2 3 1 6) 2) => 3


