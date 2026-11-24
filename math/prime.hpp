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

// 試し割りによる素数判定
inline bool is_prime(long long n) {
    if (n < 2) return false;
    for (long long p = 2; p * p <= n; p++)
        if (n % p == 0) return false;
    return true;
}
