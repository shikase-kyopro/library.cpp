#pragma once

#include <utility>

// 拡張ユークリッドの互除法
// a*x + b*y = gcd(a, b) を満たす (x, y) を x, y に格納し、gcd(a, b) を返す。
inline long long ext_gcd(long long a, long long b, long long& x, long long& y) {
    if (b == 0) {
        x = 1, y = 0;
        return a;
    }
    long long x1, y1;
    long long g = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// mod m における a の逆元を返す（gcd(a, m) = 1 が前提）。存在しない場合は -1。
inline long long mod_inv(long long a, long long m) {
    long long x, y;
    long long g = ext_gcd((a % m + m) % m, m, x, y);
    if (g != 1) return -1;
    return (x % m + m) % m;
}

// 中国剰余定理 (CRT)
// x ≡ r1 (mod m1), x ≡ r2 (mod m2) を満たす解を {余り, 法} で返す。
// 解が存在しない場合は {0, 0} を返す。
inline std::pair<long long, long long> crt(long long r1, long long m1, long long r2,
                                           long long m2) {
    long long p, q;
    long long g = ext_gcd(m1, m2, p, q);
    if ((r2 - r1) % g != 0) return {0, 0};
    long long m = m1 / g * m2;  // lcm
    long long tmp = (r2 - r1) / g % (m2 / g) * p % (m2 / g);
    long long r = (r1 + tmp * m1) % m;
    if (r < 0) r += m;
    return {r, m};
}
