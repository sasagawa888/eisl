# ISLisp for Easy-ISLisp

Edit ISLisp in desktop VS Code 1.75 or newer on Windows, Linux and macOS.
No interpreter, Node.js installation or native modules are required. The extension
does not run Lisp code.

## Install

1. Download `islisp-0.2.0.vsix` from [GitHub](https://github.com/sasagawa888/eisl/vscode-islisp).
2. In VS Code, run **Extensions: Install from VSIX...** and choose the file.
   Alternatively, run `code --install-extension ./islisp-0.2.0.vsix`.
3. Open an `.islisp` file. For shared extensions such as `.lsp` and `.lisp`,
   select **ISLisp** in the language mode menu or add this to workspace settings.

```json
{
  "files.associations": { "*.lsp": "islisp", "*.lisp": "islisp" }
}
```

Remove the earlier `local-eisl.islisp` prototype before installing this version.

## Editing

- Syntax highlighting distinguishes standard forms, built-ins and Easy-ISLisp
  extensions. Colors depend on the theme. Names are matched lexically.
- Use **Toggle Line Comment** for `;` and **Toggle Block Comment** for `#| ... |#`.
- Type `(` to close a pair automatically. Use **Go to Bracket** to jump between
  matching parentheses. Nested pairs have colors and vertical guides.
  Strings, character literals such as `#\)`, and comments are excluded from matching.
- Use **Trigger Suggest** for standard and Easy-ISLisp names.
- Press Enter or type a closing parenthesis for indentation. **Format Document**
  reindents existing code. Bodies use one indentation level, bindings and slots
  align in lists, and ordinary calls align under the first argument.

```islisp
(defun magnitude (x)
  (let* ((zero 0)
         (negative (< x zero)))
    (cond (negative
            (- x))
          (t x))))
```

The default is two spaces. Override `editor.tabSize` in `[islisp]` settings.
Keep `editor.formatOnType` enabled and `editor.autoClosingBrackets` set to
`languageDefined` for automatic editing. Formatting uses lexical rules and
does not expand macros.

## Development

Open the vscode-islisp directory and press F5. Select ISLisp for the sample
files. Run `python3 build.py` (Windows: `py -3 build.py`) to build a universal
VSIX. Attach the resulting VSIX to a GitHub release.

## License

BSD-2-Clause. See [LICENSE](LICENSE) for the copyright notice and terms.
