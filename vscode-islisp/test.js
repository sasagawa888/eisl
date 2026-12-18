// Run with node test.js. Exercise the registered providers without an editor.
const assert = require('node:assert/strict');
const Module = require('node:module');
let formatter, completion;
const mock = {
  CompletionItem: class { constructor(label) { this.label = label; } },
  CompletionItemKind: {},
  Range: class { constructor(line, start, endLine, end) { Object.assign(this, {line, end}); } },
  TextEdit: {replace: (range, prefix) => ({...range, prefix})},
  languages: {
    registerDocumentFormattingEditProvider: (_, provider) => formatter = provider,
    registerCompletionItemProvider: (_, provider) => completion = provider,
    registerOnTypeFormattingEditProvider() {}
  }
};
const original = Module.prototype.require;
Module.prototype.require = function(id) {
  return id === 'vscode' ? mock : original.call(this, id);
};
require('./extension').activate({subscriptions:[]});
Module.prototype.require = original;

function document(lines) {
  return {lineCount:lines.length, lineAt: i => ({text:lines[i]})};
}
function check(expected) {
  const lines = expected.split('\n').map(s => s.trimStart());
  for (let i = 0; i < 2; i++) {
    const edits = formatter.provideDocumentFormattingEdits(document(lines), {tabSize:2, insertSpaces:true});
    if (i) assert.equal(edits.length, 0);
    for (const {line, end, prefix} of edits) lines[line] = prefix + lines[line].slice(end);
    assert.equal(lines.join('\n'), expected);
  }
}
check(String.raw`(defun f (x)
  (let ((a #\()
        (b #\)))
    (let* ((s "a\")")
           (z #\;))
      #| ( #| )) |# |#
      (cond ((null x)
              (lambda ()
                z))
            (t x))))) ; (
(defclass <x> ()
  ((a)
   (b)))
(defmethod f ((x <x>))
  (list x
        x))`);
const suggest = text => completion.provideCompletionItems(document([text]), {line:0, character:text.length});
assert(suggest('(def').some(item => item.label === 'defun'));
for (const text of ['; (', '"(', '#| #| |# (', '#\\']) assert.equal(suggest(text), undefined);
