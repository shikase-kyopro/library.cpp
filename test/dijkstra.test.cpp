#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"

#include <algorithm>
#include <cstdio>
#include <vector>

#include "graph/dijkstra.hpp"

int main() {
    int n, m, s, t;
    scanf("%d %d %d %d", &n, &m, &s, &t);
    Dijkstra<long long> d(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        scanf("%d %d %lld", &a, &b, &c);
        d.add_edge(a, b, c);
    }
    auto [dist, prev] = d.shortest_path_with_prev(s);
    if (dist[t] == Dijkstra<long long>::INF) {
        printf("-1\n");
        return 0;
    }
    // t から s へ prev をたどって経路を復元
    std::vector<int> path;
    for (int v = t; v != -1; v = prev[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    printf("%lld %d\n", dist[t], (int)path.size() - 1);
    for (int i = 0; i + 1 < (int)path.size(); i++) {
        printf("%d %d\n", path[i], path[i + 1]);
    }
    return 0;
}
