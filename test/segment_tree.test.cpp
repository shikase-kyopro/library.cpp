#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite"

#include <cstdio>

#include "data_structure/segment_tree.hpp"
#include "math/modint.hpp"

using mint = modint998244353;

// 一次関数 f(x) = a*x + b をモノイドとして扱う。
// 合成は「右側を先に適用」: 区間 [l, r) に対し f_{r-1}(...f_l(x)).
struct Affine {
    mint a, b;
};

Affine op(Affine l, Affine r) {
    // r(l(x)) = r.a*(l.a*x + l.b) + r.b
    return {r.a * l.a, r.a * l.b + r.b};
}
Affine e() { return {mint(1), mint(0)}; }

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    std::vector<Affine> init(n);
    for (int i = 0; i < n; i++) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        init[i] = {mint(a), mint(b)};
    }
    SegmentTree<Affine, op, e> seg(init);
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 0) {
            long long p, c, d;
            scanf("%lld %lld %lld", &p, &c, &d);
            seg.set((int)p, {mint(c), mint(d)});
        } else {
            long long l, r, x;
            scanf("%lld %lld %lld", &l, &r, &x);
            Affine f = seg.prod((int)l, (int)r);
            printf("%lld\n", (f.a * mint(x) + f.b).val());
        }
    }
    return 0;
}
