# library.cpp

競技プログラミング（AtCoder 想定）向けの C++ ライブラリ。

- **言語 / 標準**: C++20
- **形式**: ヘッダオンリー（`.hpp` を `#include` するだけ）
- **依存**: 標準ライブラリのみ（ACL 非依存・自己完結）

## ディレクトリ構成

```
library.cpp/
├── data_structure/
│   ├── union_find.hpp        Union-Find（素集合データ構造）
│   ├── fenwick_tree.hpp      Fenwick Tree / BIT（一点加算・区間和）
│   ├── segment_tree.hpp      Segment Tree（一点更新・区間クエリ）
│   ├── lazy_segment_tree.hpp 遅延評価 Segment Tree（区間更新・区間クエリ）
│   └── sparse_table.hpp      Sparse Table（冪等モノイドの区間クエリ O(1)）
├── graph/
│   └── dijkstra.hpp          単一始点最短路（非負重み）
├── math/
│   ├── modint.hpp            静的 modint（998244353 / 1000000007）
│   ├── combination.hpp       二項係数（nCr / nPr / nHr）
│   ├── prime.hpp             篩・素因数分解・約数列挙・素数判定
│   │                         （+ Miller-Rabin / Pollard's rho の高速版）
│   └── ext_gcd.hpp           拡張ユークリッド・mod 逆元・CRT
├── util/
│   └── compress.hpp          座標圧縮
└── test/
    └── smoke_test.cpp        全ライブラリの動作確認
```

## 使い方

必要なヘッダを相対パスで include するだけです。

```cpp
#include "data_structure/union_find.hpp"
#include "math/modint.hpp"

int main() {
    UnionFind uf(5);
    uf.merge(0, 1);
    // ...
}
```

### 簡単な例

**Union-Find**
```cpp
UnionFind uf(n);
uf.merge(a, b);        // a, b を併合
uf.same(a, b);         // 同じ集合か
uf.size(a);            // a の属する集合のサイズ
uf.groups();           // 連結成分ごとの頂点集合
```

**Fenwick Tree (BIT)**
```cpp
FenwickTree<long long> ft(n);
ft.add(i, x);          // a[i] += x
ft.sum(l, r);          // a[l] + ... + a[r-1]
```

**Segment Tree**
```cpp
long long op(long long a, long long b) { return a + b; }  // モノイド演算
long long e() { return 0; }                               // 単位元
SegmentTree<long long, op, e> st(vec);
st.set(i, x);          // a[i] = x
st.prod(l, r);         // op(a[l], ..., a[r-1])
```

**Lazy Segment Tree**（区間加算・区間和の例は `test/smoke_test.cpp` を参照）
```cpp
LazySegmentTree<S, op, e, F, mapping, composition, id> st(vec);
st.apply(l, r, f);     // 区間に作用素 f を適用
st.prod(l, r);         // 区間クエリ
```

**modint / 二項係数**
```cpp
using mint = modint998244353;
mint a = 5, b = 3;
(a / b).val();                 // mod 上の除算
Combination<mint> comb(200000);
comb.C(n, r);                  // nCr
```

**Dijkstra**
```cpp
Dijkstra<long long> d(n);
d.add_edge(u, v, w);           // 有向辺
d.add_edge_undirected(u, v, w);
auto dist = d.shortest_path(s);
```

## テスト

### ローカルのスモークテスト

全ライブラリをまとめて動かす簡易テスト。

```bash
g++ -std=c++20 -O2 -Wall -Wextra test/smoke_test.cpp -o smoke && ./smoke
```

### online-judge-verify-helper による自動 verify

[online-judge-verify-helper](https://github.com/online-judge-tools/verification-helper)
（`oj-verify`）を使い、実際のジャッジ（Library Checker / AOJ）でライブラリを検証します。

- 設定: `.verify-helper/config.toml`（C++20 でコンパイル）
- CI: `.github/workflows/verify.yml`（push / PR で自動実行）
- verify 用ファイル: `test/*.test.cpp`（先頭に `#define PROBLEM "<URL>"`）

ローカルで実行する場合:

```bash
pip3 install online-judge-verify-helper
oj-verify all        # 全 .test.cpp を verify
oj-verify run test/union_find.test.cpp   # 個別
```

#### 自動生成ドキュメント

verify 結果付きのドキュメントを GitHub Pages に公開します。

- 公開先: <https://shikase-kyopro.github.io/library.cpp/>
- 原稿設定: `.verify-helper/docs/`
- ビルド・デプロイ: `.github/workflows/verify.yml`

GitHub Pages の Source には **GitHub Actions** を使用します。`gh-pages` ブランチや Personal Access Token は不要です。

#### verify 一覧

| ライブラリ | verify 問題 |
|---|---|
| `union_find.hpp` | [Library Checker: Unionfind](https://judge.yosupo.jp/problem/unionfind) |
| `fenwick_tree.hpp` | [Library Checker: Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) |
| `segment_tree.hpp`（+ `modint.hpp`） | [Library Checker: Point Set Range Composite](https://judge.yosupo.jp/problem/point_set_range_composite) |
| `lazy_segment_tree.hpp`（+ `modint.hpp`） | [Library Checker: Range Affine Range Sum](https://judge.yosupo.jp/problem/range_affine_range_sum) |
| `sparse_table.hpp` | [Library Checker: Static RMQ](https://judge.yosupo.jp/problem/staticrmq) |
| `dijkstra.hpp` | [Library Checker: Shortest Path](https://judge.yosupo.jp/problem/shortest_path) |
| `prime.hpp`（factorize） | [Library Checker: Factorize](https://judge.yosupo.jp/problem/factorize) |
| `prime.hpp`（sieve） | [Library Checker: Enumerate Primes](https://judge.yosupo.jp/problem/enumerate_primes) |
| `ext_gcd.hpp` | [AOJ NTL_1_E: Extended Euclid Algorithm](https://onlinejudge.u-aizu.ac.jp/courses/library/6/NTL/1/NTL_1_E) |

> `combination.hpp` と `util/compress.hpp` は対応する公開ジャッジ問題が乏しいため、
> 現状は `test/smoke_test.cpp` のアサーションでのみ検証しています。

AtCoder はテストケースが公開されていないため、oj-verify の直接の検証対象には使えません
（Library Checker と AOJ が主な対象です）。
