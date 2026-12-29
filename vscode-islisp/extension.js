const vscode = require('vscode');
const grammar = require('./islisp.tmLanguage.json');

// Reuse the grammar's literal alternatives so highlighting and suggestions agree.
const words = grammar.patterns.flatMap(({name, match}) => {
  if (!/^(keyword.control|support\.|constant.language|storage.modifier)/.test(name)) return [];
  return match.slice(4, match.indexOf(')(?=')).replace(/\\/g, '').split('|').map(word =>
    new vscode.CompletionItem(word, name.startsWith('support.') ?
      vscode.CompletionItemKind.Function : vscode.CompletionItemKind.Keyword));
});

const bodies = new Set(('defun defmacro defpublic defmodule defgeneric defgeneric* defmethod defclass ' +
  'let let* dynamic-let mt-let lambda cond case case-using flet labels if progn while for ' +
  'block catch unwind-protect with-handler with-open-input-file with-open-output-file ' +
  'with-open-io-file with-standard-input with-standard-output with-error-output').split(' '));

function indent(frame, closing, size) {
  if (!frame) return 0;
  if (closing) return frame.col;
  if (frame.sequence) return frame.first ?? frame.col + 1;
  if (frame.head === 'cond' && frame.arg !== undefined) return frame.arg;
  if (frame.clause || bodies.has(frame.head)) return frame.col + size;
  return frame.arg ?? frame.col + size;
}

// Track direct children only. A nested form counts once, at its opening paren.
function scan(line, state) {
  const stack = state.stack;
  function child(col, token) {
    const parent = stack.at(-1);
    if (!parent) return;
    if (!parent.count) {
      parent.first = col;
      parent.head = token.toLowerCase();
    } else if (parent.count === 1) parent.arg = col;
    parent.count++;
  }
  state.comment = false;
  for (let i = 0; i < line.length; i++) {
    const c = line[i], pair = line.slice(i, i + 2);
    if (state.block) {
      if (pair === '#|') { state.block++; i++; }
      else if (pair === '|#') { state.block--; i++; }
    } else if (state.quote) {
      if (c === '\\') i++;
      else if (c === state.quote) state.quote = '';
    } else if (c === ';') {
      state.comment = true;
      break;
    } else if (pair === '#|') {
      state.block++;
      i++;
    } else if (pair === '#\\') {
      child(i, '');
      const literal = line.slice(i + 2).match(/^(?:space|newline|tab|return|.)/iu);
      state.character = !literal;
      i += 1 + (literal?.[0].length || 0);
    } else if (pair === '|>' && (i + 2 === line.length || /[\s()";'\x60,]/.test(line[i + 2]))) {
      child(i, pair);
      i++;
    } else if (c === '"' || c === '|') {
      child(i, '');
      state.quote = c;
    } else if (c === '(') {
      const p = stack.at(-1);
      const sequence = p && ((p.count === 1 && /^(let\*?|dynamic-let|mt-let|flet|labels|lambda)$/.test(p.head)) ||
        (p.count === 2 && /^(defun|defmacro|defpublic|defclass|defmethod)$/.test(p.head)) ||
        (p.count === 3 && p.head === 'defclass'));
      const clause = p && /^(cond|case|case-using)$/.test(p.head);
      child(i, '');
      stack.push({col:i, count:0, sequence, clause});
    } else if (c === ')') stack.pop();
    else if (!/[\s'`,]/.test(c)) {
      const start = i;
      while (i < line.length && !/[\s()";|'`,]/.test(line[i]) && !line.startsWith('#|', i)) {
        if (line[i] === '\\') i++;
        i++;
      }
      child(start, line.slice(start, i));
      i--;
    }
  }
}

function processLines(doc, end, options, start = Infinity, cursor) {
  const state = {stack:[], block:0};
  const edits = [];
  const size = options.tabSize;
  for (let n = 0; n <= end; n++) {
    const line = doc.lineAt(n);
    const raw = line.text.slice(0, n === end ? cursor : undefined);
    const content = raw.trimStart();
    let text = raw;
    state.character = false;
    if (n >= start && !state.block && !state.quote && (content || start === end)) {
      const width = indent(state.stack.at(-1), content.startsWith(')'), size);
      const prefix = options.insertSpaces ? ' '.repeat(width) :
        '\t'.repeat(Math.floor(width / size)) + ' '.repeat(width % size);
      if (prefix !== raw.slice(0, raw.length - content.length))
        edits.push(vscode.TextEdit.replace(new vscode.Range(n, 0, n, raw.length - content.length), prefix));
      text = prefix + content;
    }
    scan(text.replace(/\t/g, (_, offset, str) => {
      const previous = offset ? str.lastIndexOf('\t', offset - 1) : -1;
      return ' '.repeat(size - (offset - previous - 1) % size);
    }), state);
  }
  return {state, edits};
}

exports.activate = context => {
  const language = 'islisp';
  context.subscriptions.push(
    vscode.languages.registerDocumentFormattingEditProvider(language, {
      provideDocumentFormattingEdits(doc, options) {
        return processLines(doc, doc.lineCount - 1, options, 0).edits;
      }
    }),
    vscode.languages.registerOnTypeFormattingEditProvider(language, {
      provideOnTypeFormattingEdits(doc, pos, ch, options) {
        return processLines(doc, pos.line, options, pos.line).edits;
      }
    }, '\n', ')'),
    vscode.languages.registerCompletionItemProvider(language, {
      provideCompletionItems(doc, pos) {
        const {state} = processLines(doc, pos.line, {tabSize:2}, Infinity, pos.character);
        if (!(state.quote || state.block || state.comment || state.character)) return words;
      }
    }, '(')
  );
};
