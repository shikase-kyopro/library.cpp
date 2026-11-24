#pragma once

#include <limits>
#include <queue>
#include <utility>
#include <vector>

// 重み付きグラフ上の単一始点最短路 (Dijkstra)
// 非負重みが前提。計算量 O((V + E) log V)。
template <class T>
struct Dijkstra {
    struct Edge {
        int to;
        T cost;
    };

    int n;
    std::vector<std::vector<Edge>> g;
    static constexpr T INF = std::numeric_limits<T>::max();

    explicit Dijkstra(int n_) : n(n_), g(n_) {}

    // 有向辺 from -> to （重み cost）を追加
    void add_edge(int from, int to, T cost) { g[from].push_back({to, cost}); }

    // 無向辺を追加
    void add_edge_undirected(int u, int v, T cost) {
        g[u].push_back({v, cost});
        g[v].push_back({u, cost});
    }

    // 始点 s からの最短距離を返す（到達不可能な頂点は INF）
    std::vector<T> shortest_path(int s) {
        std::vector<T> dist(n, INF);
        using P = std::pair<T, int>;  // {距離, 頂点}
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
        dist[s] = T{};
        pq.emplace(T{}, s);
        while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();
            if (d > dist[v]) continue;
            for (const auto& e : g[v]) {
                if (dist[v] + e.cost < dist[e.to]) {
                    dist[e.to] = dist[v] + e.cost;
                    pq.emplace(dist[e.to], e.to);
                }
            }
        }
        return dist;
    }

    // 始点 s からの最短距離と経路復元用の直前頂点を返す。
    // prev[v] = -1 は始点または到達不可能。
    std::pair<std::vector<T>, std::vector<int>> shortest_path_with_prev(int s) {
        std::vector<T> dist(n, INF);
        std::vector<int> prev(n, -1);
        using P = std::pair<T, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
        dist[s] = T{};
        pq.emplace(T{}, s);
        while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();
            if (d > dist[v]) continue;
            for (const auto& e : g[v]) {
                if (dist[v] + e.cost < dist[e.to]) {
                    dist[e.to] = dist[v] + e.cost;
                    prev[e.to] = v;
                    pq.emplace(dist[e.to], e.to);
                }
            }
        }
        return {dist, prev};
    }
};
