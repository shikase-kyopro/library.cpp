#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"

#include <algorithm>
#include <cstdio>

#include "data_structure/sparse_table.hpp"

int op(int a, int b) { return std::min(a, b); }

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    SparseTable<int, op> sp(a);
    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        printf("%d\n", sp.prod(l, r));
    }
    return 0;
}
