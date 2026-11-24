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

```bash
g++ -std=c++20 -O2 -Wall -Wextra test/smoke_test.cpp -o smoke && ./smoke
```

全ライブラリが C++20 で警告なくコンパイルでき、`smoke_test` が通ることを確認済みです。
