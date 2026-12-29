# Profiler
The interpreter has a profiler for code improvements.

## set profiler for user-defined-function
Use `(prof 'user)` to profile interpreted user-defined functions.
```
(prof 'user)
```
## set profiler for built-in-function
Use `(prof 'sys)` to profile built-in functions, special forms and compiled functions called by the interpreter.
```
(prof 'sys)
```
## clear profile data
Clear the recorded data without changing the profiling mode. In system mode, the clearing call itself appears as `PROF` in the new data.
```
(prof 'cl)
```

## print profile data
Print the elapsed time in seconds and the number of calls for each function. Times include nested calls, so their sum can exceed the total run time.

```
Easy-ISLisp Ver5.87 [20M cells]
> (load "bench/triang.lsp")
T
> (prof 'sys)
T
> (gogogo 22)
NIL
> (prof 'pr)
function-name           elapsed-time      executions
PROF                     0.000005                  1
=                        3.308711           19608149
ELT                      2.447103           16623531
AND                      3.152745            5801797
SET-ELT                  0.245050            1133552
SETF                     0.502070            1134328
+                        0.446996            5973032
COND                   101.005801            5802572
OR                      94.002218            5973807
FOR                     95.720391             162711
IF                       0.000553               1550
DYNAMIC                  0.000059               1551
MEMBER                   0.000203                775
NOT                      0.000285                775
CONS                     0.000440                776
SET-DYNAMIC              0.000530                776
LET                      0.007376                775
CONVERT                  0.000201                775
CDR                      0.000272                775
DYNAMIC-LET              9.744183                  1
T
```
## stop profiler
Stop profiling and clear all recorded data. Use `(prof 'pr)` first to see the results.
```
(prof nil)
```
