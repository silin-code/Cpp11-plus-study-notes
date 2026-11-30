#include "number_theory.hpp"
#include <cstdio>

// ============================================================
// 组合数自测台
//   ① 定点：C(5,2)=10、C(10,3)=120、边界 k=0/n/>n
//   ② 与杨辉三角递推对拍：n = 0..200, k = 0..n
// 编译：g++ -std=c++11 -Wall -Wextra -o t_comb.exe t_comb.cpp
// ============================================================

int main() {
    const int N = 200;
    vector<long long> fact, invFact;
    initComb(N, fact, invFact);

    int fail = 0;

    struct { int n, k; long long e; } cs[] = {
        {5, 2, 10}, {10, 3, 120}, {5, 0, 1}, {5, 5, 1}, {5, 6, 0},
        {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {20, 10, 184756},
    };
    for (auto &c : cs) {
        long long got = C(c.n, c.k, fact, invFact);
        if (got != c.e) { fail++; printf("C(%d,%d) = %lld  expected %lld  !!FAIL\n", c.n, c.k, got, c.e); }
        else printf("C(%3d,%3d) = %lld  OK\n", c.n, c.k, got);
    }

    // 杨辉三角对拍（独立算法）
    vector<vector<long long>> tri(N + 1);
    for (int n = 0; n <= N; n++) {
        tri[n].assign(n + 1, 1);
        for (int k = 1; k < n; k++)
            tri[n][k] = (tri[n - 1][k - 1] + tri[n - 1][k]) % MOD;
    }
    int bad = 0;
    for (int n = 0; n <= N; n++)
        for (int k = 0; k <= n; k++) {
            long long g = C(n, k, fact, invFact);
            if (g != tri[n][k]) { if (++bad <= 5) printf("MISMATCH C(%d,%d) got=%lld tri=%lld\n", n, k, g, tri[n][k]); }
        }
    printf("\n对拍杨辉三角 n=0..%d：不一致 = %d\n", N, bad);
    fail += bad;

    printf("\n%s\n", fail ? "SOME FAILED" : "ALL PASSED");
    return fail ? 1 : 0;
}
