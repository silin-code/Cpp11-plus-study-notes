#include <bits/stdc++.h>
using namespace std;

// ============================================================
// F 水质检测 对拍台
//   DP 版  vs  暴力（枚举 2^(2n) 种填法 + BFS 判连通）
// 编译：g++ -std=c++11 -O2 -Wall -Wextra -o t_water.exe t_water.cpp
// ============================================================

static int solve_dp(const string &a, const string &b) {
    int n = a.size();
    int L = 0, R = n - 1;
    while (L < n && a[L] == '.' && b[L] == '.') L++;
    while (R >= 0 && a[R] == '.' && b[R] == '.') R--;
    if (L > R) return 0;

    int up = (a[L] == '.') ? 1 : 0;
    int down = (b[L] == '.') ? 1 : 0;

    for (int j = L + 1; j <= R; j++) {
        int cu = (a[j] == '.') ? 1 : 0;
        int cd = (b[j] == '.') ? 1 : 0;
        int nu = min(up, down + cd) + cu;
        int nd = min(down, up + cu) + cd;
        up = nu; down = nd;
    }
    return min(up, down);
}

// 暴力：枚举所有填充组合（每格填/不填），BFS 判连通，取最小填充数
static int solve_brute(const string &a, const string &b) {
    int n = a.size();
    int best = INT_MAX;
    int total = 2 * n;
    for (int mask = 0; mask < (1 << total); mask++) {
        vector<vector<int>> g(2, vector<int>(n, 0));
        int cnt = 0, fill = 0;
        for (int r = 0; r < 2; r++)
            for (int j = 0; j < n; j++) {
                bool has = ((r == 0 ? a[j] : b[j]) == '#');
                bool add = (mask >> (r * n + j)) & 1;
                if (has || add) g[r][j] = 1;
                if (g[r][j]) {
                    cnt++;
                    if (!has) fill++;
                }
            }
        if (cnt == 0) { best = min(best, 0); continue; }

        // BFS
        vector<vector<int>> vis(2, vector<int>(n, 0));
        int sr = -1, sj = -1;
        for (int r = 0; r < 2 && sr < 0; r++)
            for (int j = 0; j < n && sr < 0; j++)
                if (g[r][j]) { sr = r; sj = j; }
        queue<pair<int,int>> q;
        q.push(make_pair(sr, sj));
        vis[sr][sj] = 1;
        int seen = 0;
        int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
        while (!q.empty()) {
            pair<int,int> cur = q.front(); q.pop();
            int r = cur.first, j = cur.second;
            seen++;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nj = j + dc[d];
                if (nr < 0 || nr > 1 || nj < 0 || nj >= n) continue;
                if (!g[nr][nj] || vis[nr][nj]) continue;
                vis[nr][nj] = 1;
                q.push(make_pair(nr, nj));
            }
        }
        if (seen == cnt) best = min(best, fill);
    }
    return best;
}

int main() {
    int fail = 0;

    // ---------- 定向用例 ----------
    struct { string a, b; int e; const char* note; } cs[] = {
        {".##.....#", ".#.#.#...", 5, "官方样例"},
        {"##....", "....##", 3, "反例：必须换行"},
        {"#", ".", 0, "单个检测器"},
        {"#.#", "...", 1, "同排两段"},
        {"#.#.#", "..#..", 2, "交错"},
        {"#....#", "#....#", 4, "两行都断"},
        {"..##..", "......", 0, "已连通"},
        {"....", "....", 0, "全空"},
        {"##", "##", 0, "全满"},
        {"#.", ".#", 1, "对角"},
    };
    for (auto &c : cs) {
        int g = solve_dp(c.a, c.b), e = c.e;
        if (g != e) { fail++; printf("got=%d exp=%d !!FAIL  %s\n", g, e, c.note); }
        else printf("got=%2d  OK  %s\n", g, c.note);
    }

    // ---------- 随机对拍 ----------
    srand(20261204);
    int bad = 0, tested = 0;
    for (int t = 0; t < 3000; t++) {
        int n = 1 + rand() % 7;          // n <= 7 -> 2^14 种填法
        string a(n, '.'), b(n, '.');
        for (int j = 0; j < n; j++) {
            a[j] = (rand() % 2) ? '#' : '.';
            b[j] = (rand() % 2) ? '#' : '.';
        }
        int g = solve_dp(a, b), e = solve_brute(a, b);
        tested++;
        if (g != e) {
            if (++bad <= 5) printf("MISMATCH [%s]/[%s] dp=%d brute=%d\n", a.c_str(), b.c_str(), g, e);
        }
    }
    printf("\n随机对拍 %d 组：不一致 = %d\n", tested, bad);
    fail += bad;

    printf("\n%s\n", fail ? "SOME FAILED" : "ALL PASSED");
    return fail ? 1 : 0;
}
