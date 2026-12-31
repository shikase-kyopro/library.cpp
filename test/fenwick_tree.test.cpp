#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"

#include <cstdio>

#include "data_structure/fenwick_tree.hpp"

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    FenwickTree<long long> ft(n);
    for (int i = 0; i < n; i++) {
        long long a;
        scanf("%lld", &a);
        ft.add(i, a);
    }
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 0) {
            int p;
            long long x;
            scanf("%d %lld", &p, &x);
            ft.add(p, x);
        } else {
            int l, r;
            scanf("%d %d", &l, &r);
            printf("%lld\n", ft.sum(l, r));
        }
    }
    return 0;
}
