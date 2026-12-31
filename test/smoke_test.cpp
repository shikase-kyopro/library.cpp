// ライブラリの動作確認用スモークテスト。
// g++ -std=c++20 -O2 test/smoke_test.cpp && ./a.out
#include <cassert>
#include <iostream>
#include <vector>

#include "../data_structure/fenwick_tree.hpp"
#include "../data_structure/lazy_segment_tree.hpp"
#include "../data_structure/segment_tree.hpp"
#include "../data_structure/sparse_table.hpp"
#include "../data_structure/union_find.hpp"
#include "../graph/dijkstra.hpp"
#include "../math/combination.hpp"
#include "../math/ext_gcd.hpp"
#include "../math/modint.hpp"
#include "../math/prime.hpp"
#include "../util/compress.hpp"

// ---- Segment Tree / Sparse Table 用のモノイド（区間和・区間最小） ----
long long seg_op(long long a, long long b) { return a + b; }
long long seg_e() { return 0; }

long long min_op(long long a, long long b) { return std::min(a, b); }

// ---- Lazy Segment Tree 用: 区間加算・区間和 ----
struct S {
    long long sum;
    long long len;
};
S lz_op(S a, S b) { return {a.sum + b.sum, a.len + b.len}; }
S lz_e() { return {0, 0}; }
using F = long long;
S lz_mapping(F f, S x) { return {x.sum + f * x.len, x.len}; }
F lz_composition(F f, F g) { return f + g; }
F lz_id() { return 0; }

void test_union_find() {
    UnionFind uf(5);
    uf.merge(0, 1);
    uf.merge(1, 2);
    assert(uf.same(0, 2));
    assert(!uf.same(0, 3));
    assert(uf.size(0) == 3);
    uf.merge(3, 4);
    assert((int)uf.groups().size() == 2);
    std::cout << "union_find   OK\n";
}

void test_fenwick() {
    FenwickTree<long long> ft(5);
    for (int i = 0; i < 5; i++) ft.add(i, i + 1);  // 1,2,3,4,5
    assert(ft.sum(0, 5) == 15);
    assert(ft.sum(1, 4) == 2 + 3 + 4);
    assert(ft.lower_bound(6) == 2);  // 1+2+3=6 >= 6 at index 2
    std::cout << "fenwick_tree OK\n";
}

void test_segment_tree() {
    std::vector<long long> v = {1, 2, 3, 4, 5};
    SegmentTree<long long, seg_op, seg_e> st(v);
    assert(st.prod(0, 5) == 15);
    assert(st.prod(1, 3) == 5);
    st.set(2, 10);  // 1,2,10,4,5
    assert(st.prod(0, 5) == 22);
    assert(st.all_prod() == 22);
    std::cout << "segment_tree OK\n";
}

void test_lazy_segment_tree() {
    std::vector<S> v(5, {0, 1});
    LazySegmentTree<S, lz_op, lz_e, F, lz_mapping, lz_composition, lz_id> st(v);
    st.apply(0, 3, 2);  // [2,2,2,0,0]
    st.apply(2, 5, 3);  // [2,2,5,3,3]
    assert(st.prod(0, 5).sum == 15);
    assert(st.prod(2, 4).sum == 8);
    std::cout << "lazy_segtree OK\n";
}

void test_sparse_table() {
    std::vector<long long> v = {5, 2, 8, 1, 9, 3};
    SparseTable<long long, min_op> sp(v);
    assert(sp.prod(0, 6) == 1);
    assert(sp.prod(0, 2) == 2);
    assert(sp.prod(4, 6) == 3);
    std::cout << "sparse_table OK\n";
}

void test_dijkstra() {
    Dijkstra<long long> d(4);
    d.add_edge(0, 1, 1);
    d.add_edge(1, 2, 2);
    d.add_edge(0, 2, 10);
    d.add_edge(2, 3, 1);
    auto dist = d.shortest_path(0);
    assert(dist[0] == 0);
    assert(dist[1] == 1);
    assert(dist[2] == 3);
    assert(dist[3] == 4);
    std::cout << "dijkstra     OK\n";
}

void test_modint() {
    using mint = modint998244353;
    mint a = 5, b = 3;
    assert((a + b).val() == 8);
    assert((a - b).val() == 2);
    assert((a * b).val() == 15);
    assert((a / b * b) == a);
    assert(a.pow(3).val() == 125);
    assert((mint(0) - mint(1)).val() == 998244353 - 1);
    std::cout << "modint       OK\n";
}

void test_combination() {
    using mint = modint1000000007;
    Combination<mint> comb(100);
    assert(comb.C(5, 2).val() == 10);
    assert(comb.C(10, 0).val() == 1);
    assert(comb.P(5, 2).val() == 20);
    assert(comb.H(3, 2).val() == 6);  // C(4,2)=6
    assert(comb.C(5, 6).val() == 0);
    std::cout << "combination  OK\n";
}

void test_prime() {
    auto is_p = sieve(20);
    assert(is_p[2] && is_p[13] && !is_p[1] && !is_p[15]);
    auto fs = factorize(360);  // 2^3 * 3^2 * 5
    assert(fs.size() == 3 && fs[0] == std::make_pair(2LL, 3) &&
           fs[1] == std::make_pair(3LL, 2) && fs[2] == std::make_pair(5LL, 1));
    auto ds = divisors(12);  // 1,2,3,4,6,12
    assert((ds == std::vector<long long>{1, 2, 3, 4, 6, 12}));
    assert(is_prime(97) && !is_prime(91));
    auto spf = smallest_prime_factors(20);
    assert(spf[12] == 2 && spf[15] == 3 && spf[17] == 17);
    // 大きな数向け (Miller-Rabin / Pollard's rho)
    assert(is_prime_fast(998244353ULL) && !is_prime_fast(998244353ULL * 2));
    auto ff = factorize_fast(1000000007LL * 998244353LL);
    assert(ff.size() == 2 && ff[0].first == 998244353LL &&
           ff[1].first == 1000000007LL);
    std::cout << "prime        OK\n";
}

void test_ext_gcd() {
    long long x, y;
    long long g = ext_gcd(12, 18, x, y);
    assert(g == 6 && 12 * x + 18 * y == 6);
    assert(mod_inv(3, 7) == 5);  // 3*5=15≡1 mod7
    auto [r, m] = crt(2, 3, 3, 5);  // x≡2(3), x≡3(5) -> x≡8(15)
    assert(r == 8 && m == 15);
    std::cout << "ext_gcd      OK\n";
}

void test_compress() {
    std::vector<int> v = {40, 10, 40, 30, 10};
    Compress<int> cp(v);
    assert(cp.size() == 3);     // {10,30,40}
    assert(cp(10) == 0);
    assert(cp(30) == 1);
    assert(cp(40) == 2);
    assert(cp.inv(2) == 40);
    std::cout << "compress     OK\n";
}

int main() {
    test_union_find();
    test_fenwick();
    test_segment_tree();
    test_lazy_segment_tree();
    test_sparse_table();
    test_dijkstra();
    test_modint();
    test_combination();
    test_prime();
    test_ext_gcd();
    test_compress();
    std::cout << "\nAll tests passed!\n";
    return 0;
}
