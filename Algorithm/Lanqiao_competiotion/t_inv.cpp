#include "number_theory.hpp"
#include <cstdio>
#include <cstdlib>

// ============================================================
// inv 自测台
//   ① 定点：inv(3,7)=5、inv(2,1e9+7)=500000004、inv(1,7)=1
//   ② 恒等式：a * inv(a,p) % p == 1，对 a = 1..100000 全验证
//   ③ 除法语义：a * inv(b) * b % p == a % p
// 编译：g++ -std=c++11 -Wall -Wextra -o t_inv.exe t_inv.cpp
// ============================================================

int main() {
    const long long P = 1000000007LL;
    int fail = 0;

    // ---------- ① 定点 ----------
    struct { long long a, p, e; const char* note; } cs[] = {
        {3, 7, 5, "3x5=15, 15%7=1"},
        {2, P, 500000004LL, "2x500000004=1e9+8"},
        {1, 7, 1, "1 的逆元是 1"},
        {5, 7, 3, "5x3=15%7=1"},
    };
    for (auto &c : cs) {
        long long got = inv(c.a, c.p);
        if (got != c.e) { fail++; printf("inv(%lld,%lld) = %lld  expected %lld  !!FAIL  %s\n", c.a, c.p, got, c.e, c.note); }
        else printf("inv(%lld, %lld) = %lld  OK  %s\n", c.a, c.p, got, c.note);
    }

    // ---------- ② 恒等式 a * inv(a) ≡ 1 ----------
    int bad = 0;
    for (long long a = 1; a <= 100000; a++) {
        if (a * inv(a, P) % P != 1) {
            if (++bad <= 5) printf("a=%lld: a*inv(a) = %lld  !!FAIL\n", a, a * inv(a, P) % P);
        }
    }
    printf("\na * inv(a) %% p == 1，a=1..100000：%s\n", bad ? "有不成立" : "全部成立");
    fail += bad;

    // ---------- ③ 除法语义：a/b 等价于 a*inv(b) ----------
    srand(20261129);
    int bad2 = 0;
    for (int t = 0; t < 10000; t++) {
        long long a = rand() % P + 1;
        long long b = rand() % 100000 + 1;
        // (a / b) 在模意义下 = a * inv(b)
        // 验证：(a * inv(b)) * b ≡ a
        long long q = a * inv(b, P) % P;
        if (q * b % P != a % P) { if (++bad2 <= 5) printf("DIV FAIL a=%lld b=%lld\n", a, b); }
    }
    printf("除法语义 (a*inv(b))*b ≡ a，10000 组：%s\n", bad2 ? "有不成立" : "全部成立");
    fail += bad2;

    printf("\n%s\n", fail == 0 ? "ALL PASSED" : "SOME FAILED");
    return fail ? 1 : 0;
}
