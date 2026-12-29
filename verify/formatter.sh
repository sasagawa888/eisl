#!/bin/sh
# Run from the project root with a freshly built EISL.
set -eu
export EASY_ISLISP="$PWD"
eisl="$PWD/eisl"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"

mkdir 'dir.v1'
printf '%s' '(defun plus1(x)(+ x 1))' >input
printf '%s\n' '(defun plus1 (x)' '    (+ x 1) )' >expected
cp input 'dir.v1/my file.v1.lsp'
printf '%s\n' '(print 2)' >second
cp second 'dir.v1/my file.v2.lsp'
"$eisl" -f -e '(formatter "./dir.v1/my file.v1.lsp") (formatter "dir.v1/my file.v2.lsp")'
cmp input 'dir.v1/my file.v1.org'
cmp second 'dir.v1/my file.v2.org'
cmp expected 'dir.v1/my file.v1.lsp'

# If the backup cannot be created, the source must remain untouched.
mkdir blocked.org
cp input blocked.lsp
if "$eisl" -f -e '(formatter "blocked.lsp")' >error.log 2>&1; then
    exit 1
fi
cmp input blocked.lsp
test -z "$(find . -name '*.tmp.*')"

"$eisl" -f -e "(formatter 'stdio)" <input >actual
cmp expected actual
echo "(formatter 'stdio)" >stdio.lsp
"$eisl" -f -s stdio.lsp <input >actual
cmp expected actual
{ echo "(formatter 'stdio)"; cat input; } | "$eisl" -f -r >repl
grep -F '(defun plus1 (x)' repl >/dev/null
grep -F '(+ x 1)' repl >/dev/null

# Formatting must preserve literal tokens and every form in a method body.
cat >forms.lsp <<'LISP'
(defun literals () (list "abc" "~A~%" "x\"y" "''abc''" #\a #\\))
(defmethod empty-method ())
(defmethod many-forms :before (x) (print x) (+ 1 x))
LISP
"$eisl" -f -e "(formatter 'stdio)" <forms.lsp >formatted.lsp
"$eisl" -r -e '(let ((a (open-input-file "forms.lsp"))
                    (b (open-input-file "formatted.lsp"))
                    (end (gensym)))
                (for ((i 0 (+ i 1))) ((= i 3))
                  (if (not (equal (read a) (read b)))
                      (error "Formatter changed form ~A" i)))
                (if (not (eq (read b nil end) end))
                    (error "Extra formatter output" nil)))'
