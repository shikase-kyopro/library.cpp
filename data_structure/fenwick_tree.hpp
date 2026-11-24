#pragma once

#include <cassert>
#include <vector>

// Fenwick Tree (Binary Indexed Tree)
// 一点加算・区間和を O(log N) で処理する。0-indexed インターフェース。
template <class T>
struct FenwickTree {
    int n;
    std::vector<T> dat;

    FenwickTree() : n(0) {}
    explicit FenwickTree(int n_) : n(n_), dat(n_ + 1, T{}) {}

    // a[p] += x
    void add(int p, T x) {
        assert(0 <= p && p < n);
        for (int i = p + 1; i <= n; i += i & -i) dat[i] += x;
    }

    // a[0] + a[1] + ... + a[r-1]
    T sum(int r) const {
        assert(0 <= r && r <= n);
        T s = T{};
        for (int i = r; i > 0; i -= i & -i) s += dat[i];
        return s;
    }

    // a[l] + ... + a[r-1]
    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return sum(r) - sum(l);
    }

    // a[0]+...+a[p] >= x となる最小の p を返す（非負・単調増加の列向け）。
    // 条件を満たさない場合は n を返す。
    int lower_bound(T x) const {
        int pos = 0;
        int k = 1;
        while (2 * k <= n) k <<= 1;
        for (; k > 0; k >>= 1) {
            if (pos + k <= n && dat[pos + k] < x) {
                pos += k;
                x -= dat[pos];
            }
        }
        return pos;
    }
};
