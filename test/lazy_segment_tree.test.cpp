#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum"

#include <cstdio>

#include "data_structure/lazy_segment_tree.hpp"
#include "math/modint.hpp"

using mint = modint998244353;

// 値: 区間和 sum と区間長 len
struct S {
    mint sum;
    int len;
};
// 作用素: f(x) = a*x + b を区間の各要素に適用
struct F {
    mint a, b;
};

S op(S l, S r) { return {l.sum + r.sum, l.len + r.len}; }
S e() { return {mint(0), 0}; }

S mapping(F f, S x) { return {f.a * x.sum + f.b * mint(x.len), x.len}; }
// composition(f, g): g を先に適用した後 f を適用 -> f(g(x)) = a_f*(a_g*x+b_g)+b_f
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {mint(1), mint(0)}; }

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    std::vector<S> init(n);
    for (int i = 0; i < n; i++) {
        long long a;
        scanf("%lld", &a);
        init[i] = {mint(a), 1};
    }
    LazySegmentTree<S, op, e, F, mapping, composition, id> seg(init);
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 0) {
            long long l, r, b, c;
            scanf("%lld %lld %lld %lld", &l, &r, &b, &c);
            seg.apply((int)l, (int)r, {mint(b), mint(c)});
        } else {
            long long l, r;
            scanf("%lld %lld", &l, &r);
            printf("%lld\n", seg.prod((int)l, (int)r).sum.val());
        }
    }
    return 0;
}
