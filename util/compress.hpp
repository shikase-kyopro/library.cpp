#pragma once

#include <algorithm>
#include <vector>

// 座標圧縮
// 値の集合を 0-indexed の連番に対応付ける。
template <class T>
struct Compress {
    std::vector<T> xs;

    Compress() = default;
    explicit Compress(const std::vector<T>& v) : xs(v) { build(); }

    // 値を追加（build 前に呼ぶ）
    void add(const T& x) { xs.push_back(x); }

    // 重複除去・ソートして圧縮テーブルを構築
    void build() {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    }

    // 圧縮後の値の種類数
    int size() const { return (int)xs.size(); }

    // 値 x に対応する圧縮後インデックス (0-indexed)
    int operator()(const T& x) const {
        return (int)(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin());
    }

    // 圧縮後インデックス i に対応する元の値
    T inv(int i) const { return xs[i]; }
};
