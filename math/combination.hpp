#pragma once

#include <cassert>
#include <vector>

// 二項係数 (modint 前提)
// 階乗・階乗の逆元を前計算し、nCr / nPr / nHr を O(1) で求める。
// テンプレート引数 mint は modint 型（val(), inv(), pow() を持つこと）。
template <class mint>
struct Combination {
    std::vector<mint> fac, finv;

    Combination() = default;
    // n までの階乗を前計算
    explicit Combination(int n) { init(n); }

    void init(int n) {
        assert(n >= 0);
        fac.assign(n + 1, mint(1));
        finv.assign(n + 1, mint(1));
        for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * mint(i);
        finv[n] = fac[n].inv();
        for (int i = n; i >= 1; i--) finv[i - 1] = finv[i] * mint(i);
    }

    // n! （前計算範囲内）
    mint fact(int n) const {
        assert(0 <= n && n < (int)fac.size());
        return fac[n];
    }

    // nCr
    mint C(int n, int r) const {
        if (r < 0 || n < 0 || r > n) return mint(0);
        assert(n < (int)fac.size());
        return fac[n] * finv[r] * finv[n - r];
    }

    // nPr
    mint P(int n, int r) const {
        if (r < 0 || n < 0 || r > n) return mint(0);
        assert(n < (int)fac.size());
        return fac[n] * finv[n - r];
    }

    // nHr : n 種類から重複を許して r 個選ぶ (= C(n+r-1, r))
    mint H(int n, int r) const {
        if (n < 0 || r < 0) return mint(0);
        if (n == 0) return mint(r == 0 ? 1 : 0);
        return C(n + r - 1, r);
    }
};
