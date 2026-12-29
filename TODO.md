# Easy-ISLisp 重大な不具合の修正記録

- [x] **等号の対称性**　巨大数や整数と浮動小数点数の混合比較で、引数の順序により `=` の結果が変わっていた。修正後は `(= 3 2.9999999999999996)` も引数を逆にした式も `T` を返す。
- [x] **等号と大小比較の矛盾**　`0.0` と `1.0e-17` で `=` と `<` が同時に成立していた。修正後は `=` が `T`、`<` が `NIL`。境界値を含む480件で矛盾は検出されなかった。
- [x] **整数変換での符号反転**　`(ceiling 1.0e20)` と `(truncate 1.0e20)` が負数を返していた。修正後はどちらも整数 `100000000000000000000` を返す。
- [x] **expt の例外通知漏れ**　底が `1.0000000000000002` のとき、指数が `*most-positive-float*` ならオーバーフロー、`*most-negative-float*` ならアンダーフローを再び通知するようにした。
- [x] **bignum から浮動小数点数への変換精度**　変換途中の丸め誤差を解消した。10¹⁸〜10³⁰⁸ の整数値を持つ浮動小数点数とその負数を整数にして元の値と比較したところ、正負それぞれ291件中199件あった不一致が0件になった。
- [x] **2⁵³ 付近とそれ以上の混合比較**　異なる値を等しいと判定していた。修正後は `(> 9007199254740993 9007199254740992.0)` が `T` を返し、境界値など300件の不一致が128件から0件になった。

## 保留事項

- [ ] **`labels` で組み込み関数名を使った場合のコンパイラ不一致（保留）**　`verify/stress1.lsp` の `test-labels8` は `labels` 内で `+` を `(x y) -> (* x y)` と定義し、`(test-labels8 3)` が `30` になることを期待する。Linux x86-64 の Easy-ISLisp Ver5.87 で、インタプリタは修正前 `13`、局所関数を優先する変更後 `30`。コンパイル版は修正前後とも `13`。

  インタプリタでは `syntax.c` の `f_labels` が関数をレキシカル環境に登録する一方、`main.c` の `eval` が `subrp` / `fsubrp` を `functionp` より先に判定していた。`eval` の判定順変更で局所関数が組み込み関数より先に呼ばれ、stress1 のインタプリタ実行は期待値と一致した。

  コンパイラの `library/compiler.lsp` は2引数の `=`, `<`, `<=`, `>`, `>=`, `+`, `-`, `*`, `mod`, `eq` を `comp-numeric` に送り、直接演算コードを出力する。局所関数 `+` がある場合もこの経路を通る点が原因候補。`function-arg` に名前がある場合にこの最適化を避ける変更を一度試したが、コンパイル結果は依然 `13` だったため取り消した。したがってコンパイラの根本原因は未確定。

  再現確認は `./eisl -r -e '(progn (load "verify/stress1.lsp") (format (standard-output) "~S~%" (run-all)))'` と、`./eisl -c -e '(compile-file "verify/stress1.lsp")'` の後に `./eisl -r -e '(progn (load "verify/stress1.o") (format (standard-output) "~S~%" (run-all)))'`。コンパイル版の `run-all` では該当値だけ `13`、期待値は `30`。コンパイラ修正と再検証が残る。


- [ ] **コンパイラでの局所関数の参照（保留）**　`labels` や `flet` の局所関数を内側の `lambda` から呼ぶと、生成された C 関数から局所定義が見えず、実行時に未解決シンボルで異常終了する。コンパイル版の `library/combination.lsp` では `permutation` と `permutation-with-repetition` が該当する。同名の大域関数があると、次の例ではエラーなしに大域関数を呼び、誤った値を返す。

  ```lisp
  (defun bump (y) (+ y 100))
  (defun probe (x)
    (labels ((bump (y) (+ y 1)))
      (mapcar (lambda (z) (bump z)) x)))
  (probe '(1 2))  ; インタプリタでは (2 3)、コンパイル版では (101 102)
  ```

  大域関数 `bump` の定義を除くとコンパイル版は `undefined symbol: BUMP` で停止する。両現象とも2026年5月の改良前（`399cabc4`）と改良後（`5057b9cb`）で再現。既知の制限については [COMPILER.md の Lambda Limitation](documents/COMPILER.md#lambda-limitation) を参照。

- [ ] **四元数の除算 `qdiv`（保留）**　`library/quaternion.lsp` の `qdiv` は第2引数を使わず、分母に第1引数の成分の和を使っている。`(import "quaternion")` 後に `(qdiv (quaternion 1 2 3 4) (quaternion 5 6 7 8))` を実行すると、未定義の `qmult` を呼んで停止する。右除算 `(qmul x (inverse y))` と左除算 `(qmul (inverse y) x)` のどちらを採用するか決めてから修正する。回帰テストでは `i / j`（右除算は −k、左除算は k）とゼロ除算を確認する。

- [ ] **インタプリタの `catch` でコンパイル済み関数の `throw` を受けると異常終了（保留）**　`example/edlisp.lsp` をコンパイルし、次の2式を含むファイルを `./eisl -s` で実行する。

  ```lisp
  (load "example/edlisp.o")
  (catch 'exit (eval* 'not-bound nil))
  ```

  `error*` が `Undefined variable NOT-BOUND` を表示し、`(throw 'exit nil)` により `catch` が `NIL` を返すはずだが、メッセージの表示後にセグメンテーションフォルト（終了コード139）が発生する。Linux x86-64 で教育用インタプリタの修正前後ともに再現。コンパイル版の `(islisp)` 内では同じ未定義変数エラー後も入力を続けられた。根本原因は未確認。

- [ ] **コンパイル版 formatter で入れ子のS式が崩れる（保留）**　library/formatter.lsp をコンパイルして library/formatter.o を作り、formatter に stdio を渡して次のような入れ子の式を入力すると、リストの括弧や演算子の位置が崩れた出力になる。

  (defun fact (n) (if (= n 0) 1 (* n (fact (- n 1)))))

  ソース版では整形結果が正常で、コンパイル版だけで再現する。修正前の library/formatter.lsp でも同様の出力を確認した。直近の変更で追加した入れ子の式のEOF検出とは別の問題とみられるが、原因は未特定。インタプリタ版での使用は正常。

- [ ] **Prolog の組み込み述語とマニュアルの不一致（保留）**　`documents/PROLOG.md` にある `load`、`system`、`defun`、`defgeneric`、`defmethod`、`findall`、`length`、`member` は `example/prolog.lsp` の `setup` に登録されていない。`(load "./example/prolog.lsp")`、`(prolog)` の順に実行し、`(member a (a b))` を入力すると `YES` ではなく `Existence error` になる。各述語を実装するか、対応一覧を現状に合わせるか決める。

- [ ] **Lisp から Prolog を利用する例が動作しない（保留）**　`example/prolog.lsp` の `peisl` モジュールが公開する関数は `prolog` のみ。ロード後に Lisp 側で `(assert '(human jhon))` を実行すると `Unbound function at EVAL ASSERT` になる。`-?` と `~?` も未定義で、`example/prolog-test.lsp` は3行目で停止する。組み込み用の関数を提供するか、`documents/PROLOG.md` とサンプルを見直すか決める。提供する場合は、掲載例で `_x` の値が `JHON` になることと、`findall` を使うサンプルの `(foo)` を確認する。

- [ ] **Prolog で空リストを含む入力がデバッガに落ちる（保留）**　`(prolog)` のプロンプトで `(defun foo () 1)` を入力すると `Not a cons at CAR NIL` が発生し、EISL のデバッガに入る。`(defun foo (x) x)` では `Existence error` を表示して入力を続けられる。`example/prolog.lsp` の `findvar1` から呼ばれる `variantp` が空リストに `car` を適用する可能性を調べ、未登録の述語でも Prolog の入力を続けられることを確認する。
