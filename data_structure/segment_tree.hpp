#pragma once

#include <cassert>
#include <functional>
#include <vector>

// Segment Tree
// モノイド (集合 S, 二項演算 op, 単位元 e) 上の一点更新・区間クエリ。
// 各操作 O(log N)。
template <class S, S (*op)(S, S), S (*e)()>
struct SegmentTree {
    int n, size, log;
    std::vector<S> d;

    SegmentTree() : SegmentTree(0) {}
    explicit SegmentTree(int n_) : SegmentTree(std::vector<S>(n_, e())) {}
    explicit SegmentTree(const std::vector<S>& v) : n((int)v.size()) {
        log = 0;
        while ((1 << log) < n) log++;
        size = 1 << log;
        d.assign(2 * size, e());
        for (int i = 0; i < n; i++) d[size + i] = v[i];
        for (int i = size - 1; i >= 1; i--) update(i);
    }

    void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }

    // a[p] = x
    void set(int p, S x) {
        assert(0 <= p && p < n);
        p += size;
        d[p] = x;
        for (int i = 1; i <= log; i++) update(p >> i);
    }

    // a[p]
    S get(int p) const {
        assert(0 <= p && p < n);
        return d[p + size];
    }

    // op(a[l], ..., a[r-1])
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        S sml = e(), smr = e();
        l += size, r += size;
        while (l < r) {
            if (l & 1) sml = op(sml, d[l++]);
            if (r & 1) smr = op(d[--r], smr);
            l >>= 1, r >>= 1;
        }
        return op(sml, smr);
    }

    // op(a[0], ..., a[n-1])
    S all_prod() const { return d[1]; }
};
