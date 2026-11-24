#define PROBLEM \
    "https://onlinejudge.u-aizu.ac.jp/courses/library/6/NTL/1/NTL_1_E"

#include <cstdio>

#include "math/ext_gcd.hpp"

int main() {
    long long a, b;
    scanf("%lld %lld", &a, &b);
    long long x, y;
    ext_gcd(a, b, x, y);
    // a*x + b*y = gcd(a, b) を満たす (x, y) を出力
    printf("%lld %lld\n", x, y);
    return 0;
}
