#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_primes"

#include <cstdio>
#include <vector>

#include "math/prime.hpp"

int main() {
    int n, a, b;
    scanf("%d %d %d", &n, &a, &b);
    auto is_p = sieve(n);
    std::vector<int> primes;
    for (int i = 2; i <= n; i++)
        if (is_p[i]) primes.push_back(i);
    // a*i + b 番目 (0-indexed) の素数を出力
    std::vector<int> ans;
    for (int i = 0; a * i + b < (int)primes.size(); i++) {
        ans.push_back(primes[a * i + b]);
    }
    printf("%d %d\n", (int)primes.size(), (int)ans.size());
    for (int i = 0; i < (int)ans.size(); i++) {
        printf("%d%c", ans[i], i + 1 == (int)ans.size() ? '\n' : ' ');
    }
    if (ans.empty()) printf("\n");
    return 0;
}
