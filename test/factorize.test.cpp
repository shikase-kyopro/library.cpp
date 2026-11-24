#define PROBLEM "https://judge.yosupo.jp/problem/factorize"

#include <cstdio>
#include <vector>

#include "math/prime.hpp"

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        long long a;
        scanf("%lld", &a);
        std::vector<long long> ps;
        for (auto [p, cnt] : factorize_fast(a)) {
            for (int i = 0; i < cnt; i++) ps.push_back(p);
        }
        printf("%d", (int)ps.size());
        for (long long p : ps) printf(" %lld", p);
        printf("\n");
    }
    return 0;
}
