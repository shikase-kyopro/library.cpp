#pragma once

#include <cassert>
#include <vector>

// Sparse Table
// 冪等なモノイド（min, max, gcd など）上の区間クエリを
// 前計算 O(N log N)、クエリ O(1) で処理する。更新は不可。
template <class S, S (*op)(S, S)>
struct SparseTable {
    int n;
    std::vector<int> lg;
    std::vector<std::vector<S>> table;

    SparseTable() = default;
    explicit SparseTable(const std::vector<S>& v) : n((int)v.size()) {
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;
        int k = (n > 0 ? lg[n] + 1 : 1);
        table.assign(k, std::vector<S>(n));
        for (int i = 0; i < n; i++) table[0][i] = v[i];
        for (int j = 1; j < k; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                table[j][i] = op(table[j - 1][i], table[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    // op(a[l], ..., a[r-1])  （l < r が前提）
    S prod(int l, int r) const {
        assert(0 <= l && l < r && r <= n);
        int j = lg[r - l];
        return op(table[j][l], table[j][r - (1 << j)]);
    }
};
