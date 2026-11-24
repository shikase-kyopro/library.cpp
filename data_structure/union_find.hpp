#pragma once

#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>

// Union-Find (Disjoint Set Union)
// 経路圧縮 + union by size。各操作はほぼ O(alpha(N))。
struct UnionFind {
    // data[x] >= 0 : 親ノード
    // data[x] <  0 : 根であり、-data[x] が属する集合のサイズ
    std::vector<int> data;

    UnionFind() = default;
    explicit UnionFind(int n) : data(n, -1) {}

    // x の属する集合の根を返す
    int leader(int x) {
        assert(0 <= x && x < (int)data.size());
        if (data[x] < 0) return x;
        return data[x] = leader(data[x]);
    }

    // x と y を併合する。併合後の根を返す
    int merge(int x, int y) {
        x = leader(x), y = leader(y);
        if (x == y) return x;
        // サイズが大きい方を根にする
        if (-data[x] < -data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        return x;
    }

    // x と y が同じ集合に属するか
    bool same(int x, int y) { return leader(x) == leader(y); }

    // x の属する集合のサイズ
    int size(int x) { return -data[leader(x)]; }

    // 連結成分ごとの頂点集合を返す
    std::vector<std::vector<int>> groups() {
        int n = (int)data.size();
        std::vector<std::vector<int>> res(n);
        for (int i = 0; i < n; i++) res[leader(i)].push_back(i);
        res.erase(std::remove_if(res.begin(), res.end(),
                                 [](const std::vector<int>& v) { return v.empty(); }),
                  res.end());
        return res;
    }
};
