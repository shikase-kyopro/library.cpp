#pragma once

#include <cassert>
#include <iostream>

// 静的 mod を持つ modint
// AtCoder 頻出の mod: 998244353, 1000000007
template <long long MOD>
struct StaticModint {
    using mint = StaticModint;
    long long x;

    StaticModint() : x(0) {}
    StaticModint(long long v) {
        x = v % MOD;
        if (x < 0) x += MOD;
    }

    static constexpr long long mod() { return MOD; }
    long long val() const { return x; }

    mint& operator+=(const mint& r) {
        if ((x += r.x) >= MOD) x -= MOD;
        return *this;
    }
    mint& operator-=(const mint& r) {
        if ((x += MOD - r.x) >= MOD) x -= MOD;
        return *this;
    }
    mint& operator*=(const mint& r) {
        x = x * r.x % MOD;
        return *this;
    }
    mint& operator/=(const mint& r) { return *this *= r.inv(); }

    mint operator+() const { return *this; }
    mint operator-() const { return mint() - *this; }

    friend mint operator+(mint l, const mint& r) { return l += r; }
    friend mint operator-(mint l, const mint& r) { return l -= r; }
    friend mint operator*(mint l, const mint& r) { return l *= r; }
    friend mint operator/(mint l, const mint& r) { return l /= r; }

    friend bool operator==(const mint& l, const mint& r) { return l.x == r.x; }
    friend bool operator!=(const mint& l, const mint& r) { return l.x != r.x; }

    // 繰り返し二乗法による冪
    mint pow(long long n) const {
        assert(n >= 0);
        mint res(1), a(*this);
        while (n) {
            if (n & 1) res *= a;
            a *= a;
            n >>= 1;
        }
        return res;
    }

    // フェルマーの小定理による逆元（MOD は素数が前提）
    mint inv() const {
        assert(x != 0);
        return pow(MOD - 2);
    }

    friend std::ostream& operator<<(std::ostream& os, const mint& a) {
        return os << a.x;
    }
    friend std::istream& operator>>(std::istream& is, mint& a) {
        long long v;
        is >> v;
        a = mint(v);
        return is;
    }
};

using modint998244353 = StaticModint<998244353>;
using modint1000000007 = StaticModint<1000000007>;
