#define PROBLEM "https://judge.yosupo.jp/problem/unionfind"

#include <cstdio>

#include "data_structure/union_find.hpp"

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    UnionFind uf(n);
    while (q--) {
        int t, u, v;
        scanf("%d %d %d", &t, &u, &v);
        if (t == 0) {
            uf.merge(u, v);
        } else {
            printf("%d\n", uf.same(u, v) ? 1 : 0);
        }
    }
    return 0;
}
