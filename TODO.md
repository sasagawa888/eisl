# Easy-ISLisp 重大な不具合の修正記録

- [x] **等号の対称性**　巨大数や整数と浮動小数点数の混合比較で、引数の順序により `=` の結果が変わっていた。修正後は `(= 3 2.9999999999999996)` も引数を逆にした式も `T` を返す。
- [x] **等号と大小比較の矛盾**　`0.0` と `1.0e-17` で `=` と `<` が同時に成立していた。修正後は `=` が `T`、`<` が `NIL`。境界値を含む480件で矛盾は検出されなかった。
- [x] **整数変換での符号反転**　`(ceiling 1.0e20)` と `(truncate 1.0e20)` が負数を返していた。修正後はどちらも整数 `100000000000000000000` を返す。
- [x] **expt の例外通知漏れ**　底が `1.0000000000000002` のとき、指数が `*most-positive-float*` ならオーバーフロー、`*most-negative-float*` ならアンダーフローを再び通知するようにした。
- [x] **bignum から浮動小数点数への変換精度**　変換途中の丸め誤差を解消した。10¹⁸〜10³⁰⁸ の整数値を持つ浮動小数点数とその負数を整数にして元の値と比較したところ、正負それぞれ291件中199件あった不一致が0件になった。
- [x] **2⁵³ 付近とそれ以上の混合比較**　異なる値を等しいと判定していた。修正後は `(> 9007199254740993 9007199254740992.0)` が `T` を返し、境界値など300件の不一致が128件から0件になった。

## Ver5.96 で確認・対応した項目

### 修正・解消を確認したもの

- [x] **`labels` による組み込み関数名の局所定義**　`verify/stress1.lsp` の `(test-labels8 3)` は、インタプリタ版とコンパイル版の両方で期待値の `30` を返した。`(run-all)` の結果も一致した。
- [x] **四元数の除算 `qdiv`**　`library/quaternion.lsp` で右除算 `(qmul x (inverse y))` を採用した。両実行形式で `i / j = −k` とゼロ除算の例外通知を確認した。
- [x] **インタプリタの `catch` とコンパイル済み関数の `throw`**　コンパイル側に有効な受け先がない場合はインタプリタの `throw` 処理を使い、途中で抜けた `catch` の状態も復元するようにした。`example/edlisp.o` のロード後に `(catch 'exit (eval* 'not-bound nil))` を実行すると、未定義変数のメッセージを表示して `NIL` を返す。
- [x] **コンパイル版 formatter の入れ子の S 式**　`library/compiler.lsp` の `comp-cons` で引数を左から順に評価し、第2引数の評価中は第1引数の値を GC から保護するようにした。階乗関数の整形結果がソース版と一致した。
- [x] **Prolog の空リスト処理**　`example/prolog.lsp` の `variantp` で `consp` を確認してから `car` を呼ぶようにした。`(defun foo () 1)` に対して `Existence error` を表示した後も入力を続けられる。

### 現行の制約・仕様を明文化したもの

- [x] **コンパイラでの局所関数の参照**　`lambda` 内からの局所関数呼び出し、`#'` による参照、`flet` のスコープの制約を [COMPILER.md](documents/COMPILER.md#lambda-limitation) に明記した。`library/combination.lsp` の順列・重複順列では `for` を使って制約を回避した。コンパイラ自体の制約は残る。
- [x] **Prolog の組み込み述語一覧**　[PROLOG.md](documents/PROLOG.md#built-in-predicates) を `setup` に登録された20述語に合わせ、未実装の8述語を一覧から除いた。
- [x] **Lisp からの Prolog の利用**　[PROLOG.md](documents/PROLOG.md#calling-from-islisp) に、公開関数は `prolog` のみと明記した。旧サンプル `example/prolog-test.lsp` が使う Lisp 関数 `assert`、`-?`、`~?` は現行モジュールでは利用できない。

### 検証

Linux x86-64 で `make lisp` と `sh verify/all.sh` が正常終了した。`cons` の評価順序・GC と `catch` / `throw` の回帰テストは、`tests/compiler-order.lsp` のソース版とコンパイル版をそれぞれロードし、`tests/compiler-order-check.lsp` を実行して確認した。

## 新たに確認した要検討事項

- [ ] **順列の指定数が要素数を超える場合**　`library/combination.lsp` のロード後に `(permutation #'print 3 '(a b))` を実行すると、両実行形式で `(cdr nil)` によるエラーが発生する。`selects` に空リストが渡る場合の扱いを検討する。
- [ ] **書式文字列中のバックスラッシュ**　関数内の `(format stream "printf(\"hello\\n\");~%")` は、インタプリタ版では `printf("hello\n");`、コンパイル版では `printf("hellon");` を出力する。連続したアポストロフィの特殊処理を廃止する前から再現している。
