#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

// 素数関連ユーティリティ

// エラトステネスの篩: [0, n] の各数が素数かを返す
inline std::vector<bool> sieve(int n) {
    std::vector<bool> is_prime(n + 1, true);
    if (n >= 0) is_prime[0] = false;
    if (n >= 1) is_prime[1] = false;
    for (int i = 2; (long long)i * i <= n; i++) {
        if (!is_prime[i]) continue;
        for (int j = i * i; j <= n; j += i) is_prime[j] = false;
    }
    return is_prime;
}

// 線形篩: [0, n] の最小素因数 (smallest prime factor) を返す。
// spf[x] を使うと x の素因数分解が O(log x) で行える。
inline std::vector<int> smallest_prime_factors(int n) {
    std::vector<int> spf(n + 1);
    for (int i = 0; i <= n; i++) spf[i] = i;
    for (int i = 2; (long long)i * i <= n; i++) {
        if (spf[i] != i) continue;
        for (int j = i * i; j <= n; j += i)
            if (spf[j] == j) spf[j] = i;
    }
    return spf;
}

// 試し割りによる素因数分解: {素因数, 指数} の昇順リストを返す
inline std::vector<std::pair<long long, int>> factorize(long long n) {
    std::vector<std::pair<long long, int>> res;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p != 0) continue;
        int cnt = 0;
        while (n % p == 0) n /= p, cnt++;
        res.emplace_back(p, cnt);
    }
    if (n > 1) res.emplace_back(n, 1);
    return res;
}

// n の約数を昇順で列挙
inline std::vector<long long> divisors(long long n) {
    std::vector<long long> res;
    for (long long i = 1; i * i <= n; i++) {
        if (n % i != 0) continue;
        res.push_back(i);
        if (i != n / i) res.push_back(n / i);
    }
    std::sort(res.begin(), res.end());
    return res;
}

// 試し割りによる素数判定（n が小さいとき向け。O(√n)）
inline bool is_prime(long long n) {
    if (n < 2) return false;
    for (long long p = 2; p * p <= n; p++)
        if (n % p == 0) return false;
    return true;
}

// ---- 大きな数向け: Miller-Rabin 素数判定 + Pollard's rho 素因数分解 ----

namespace prime_internal {

// (a * b) mod m を 128bit 整数で安全に計算
inline unsigned long long mul_mod(unsigned long long a, unsigned long long b,
                                  unsigned long long m) {
    return (unsigned long long)((__uint128_t)a * b % m);
}

// (a^n) mod m
inline unsigned long long pow_mod(unsigned long long a, unsigned long long n,
                                  unsigned long long m) {
    unsigned long long r = 1 % m;
    a %= m;
    while (n) {
        if (n & 1) r = mul_mod(r, a, m);
        a = mul_mod(a, a, m);
        n >>= 1;
    }
    return r;
}

}  // namespace prime_internal

// 決定的 Miller-Rabin 素数判定。n < 2^64 に対して正しい。
inline bool is_prime_fast(unsigned long long n) {
    using namespace prime_internal;
    if (n < 2) return false;
    for (unsigned long long p : {2ull, 3ull, 5ull, 7ull, 11ull, 13ull, 17ull, 19ull,
                                 23ull, 29ull, 31ull, 37ull}) {
        if (n % p == 0) return n == p;
    }
    unsigned long long d = n - 1;
    int s = 0;
    while ((d & 1) == 0) d >>= 1, s++;
    // n < 2^64 で十分な証拠集合
    for (unsigned long long a : {2ull, 3ull, 5ull, 7ull, 11ull, 13ull, 17ull, 19ull,
                                 23ull, 29ull, 31ull, 37ull}) {
        unsigned long long x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int i = 0; i < s - 1; i++) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

namespace prime_internal {

// Pollard's rho: n の非自明な約数を 1 つ返す（n は合成数が前提）
inline unsigned long long pollard_rho(unsigned long long n) {
    if (n % 2 == 0) return 2;
    unsigned long long x = 0, y = 0, c = 1, d = 1;
    auto f = [&](unsigned long long v) { return (mul_mod(v, v, n) + c) % n; };
    for (c = 1;; c++) {
        x = y = 2;
        d = 1;
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            unsigned long long diff = x > y ? x - y : y - x;
            if (diff == 0) break;  // サイクル検出、c を変えて再試行
            d = std::__gcd(diff, n);
        }
        if (d != n && d != 0 && d != 1) return d;
    }
}

}  // namespace prime_internal

// Pollard's rho による高速素因数分解。
// 10^18 規模の大きな数でも高速に動作する。{素因数, 指数} を昇順で返す。
inline std::vector<std::pair<long long, int>> factorize_fast(long long n_signed) {
    using namespace prime_internal;
    std::vector<std::pair<long long, int>> res;
    if (n_signed <= 1) return res;
    unsigned long long n = (unsigned long long)n_signed;

    // 素因数を集めて個数を数える
    std::vector<unsigned long long> primes;
    // 再帰的に分解
    std::vector<unsigned long long> stack = {n};
    while (!stack.empty()) {
        unsigned long long m = stack.back();
        stack.pop_back();
        if (m == 1) continue;
        if (is_prime_fast(m)) {
            primes.push_back(m);
            continue;
        }
        unsigned long long d = pollard_rho(m);
        stack.push_back(d);
        stack.push_back(m / d);
    }
    std::sort(primes.begin(), primes.end());
    for (size_t i = 0; i < primes.size();) {
        size_t j = i;
        while (j < primes.size() && primes[j] == primes[i]) j++;
        res.emplace_back((long long)primes[i], (int)(j - i));
        i = j;
    }
    return res;
}
