// ============================================================
// 洛谷 P2574 XOR的艺术 —— 线段树 + lazy（翻转版）
// ------------------------------------------------------------
// 考点：lazy 的另一种含义（"待翻转"而不是"待加"）
// 复杂度：build O(n)，区间翻/查 O(log n)
// 日期：2026-12-18（周五算法日；12-19 补归档）
// ------------------------------------------------------------
// 题意：
//   长度 n 的 01 串，m 次操作：
//       0 l r    把 [l, r] 每个数取反（0 -> 1，1 -> 0）
//       1 l r    查询 [l, r] 里 1 的个数
//
//    10 6
//    1011101001
//    0 2 4
//    1 1 5      -> 3
//    0 3 7
//    1 1 10     -> 6
//    0 1 4
//    1 2 6      -> 1
//
//   约束：n, m ≤ 2×10⁵
//
// ============================================================
// 【★ 和 P3372（区间加）的区别：lazy 记的东西换了】
// ============================================================
//               P3372（加）              P2574（翻转）
//   tree 存     这段的和                 这段 1 的个数
//   lazy 存     这段每个 +多少            这段要不要翻转（0/1）
//   完全覆盖    tree += val × 个数        tree = 长度 - tree
//   覆盖时 lazy  += val                   ^= 1
//   pushdown    孩子 += pay × 个数        孩子 = 长度 - 孩子
//               孩子 lazy += pay          孩子 lazy ^= 1
//
//   ★ 为什么翻转的 lazy 用 ^= 1：
//       翻转两次 = 不翻（自反）
//       ->  只关心奇偶，0/1 异或即可
//       用 += 1 会变 2，pushdown 时不知道翻几次
//
//   ★ 为什么 tree = 长度 - tree：
//       tree 是 1 的个数
//       翻转后 1 的个数 = 原来 0 的个数 = 长度 - tree
//
// ============================================================
// 【pushdown 的三步（"债"这一层最容易卡）】
// ============================================================
//   lazy[node] = 1 表示：node 整段已经翻过，但孩子的 tree 还是旧的
//
//   ① lazy[node] == 0 -> 直接返回
//   ② 两个孩子各做两件事：
//        tree[孩子] = 孩子长度 - tree[孩子]      （长度分别是 mid-l+1 和 r-mid）
//        lazy[孩子] ^= 1                         和 tree 成对做！
//   ③ lazy[node] = 0
//
//   ★ 孩子的 lazy 也必须 ^= 1：
//       只有翻 tree 不记 lazy -> 下一层 pushdown 时债断掉，更深叶子永远拿不到
//
// 【什么时候调 pushdown】
//   update/query 里"不完全覆盖 -> 要分裂"的时候
//   完全覆盖的路径直接改 tree/lazy 就 return，不需要（根本不看孩子）
//
// ============================================================
// 【★ 本次两个 bug】
// ============================================================
//   ① build 的叶子没写 return
//        if (l == r) { tree[node] = a[r]; }       // 缺 return
//      -> l==r 时 mid==l，继续 build(node*2, l, l) -> 无限递归
//
//   ② 01 串用 cin >> a[i] 读（当成了 int）
//        输入是一整行 1011101001，没有空格
//        cin >> a[1] 会把整串读成一个 int（溢出）
//      -> 先读 string，再 a[i] = s[i-1] - '0'
//
// ============================================================
// 【一个无害但可以注意的】
// ============================================================
//   query 里 `int ans = 0;` 而返回 long long
//   本题 1 个数 ≤ 2×10⁵，int 够；统一成 long long ans 更整齐
//
// ============================================================
// 【验证】
// ============================================================
//   样例：3 / 6 / 1 ✓
//   官方提交通过
// ============================================================

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int n, m;
int a[200010];
ll tree[800005];
ll lazy[800005];

void pushdown(int node, int l, int r) {
    if (lazy[node] == 0) return;
    int mid = (l + r) / 2;

    // 左孩子 [l, mid]，长度 mid-l+1
    tree[node * 2] = (mid - l + 1) - tree[node * 2];
    lazy[node * 2] ^= 1;

    // 右孩子 [mid+1, r]，长度 r-mid
    tree[node * 2 + 1] = (r - mid) - tree[node * 2 + 1];
    lazy[node * 2 + 1] ^= 1;

    lazy[node] = 0;
}

void build(int node, int l, int r) {
    if (l == r) {
        tree[node] = a[r];
        return;                 // ★ 必须有
    }
    int mid = (l + r) / 2;
    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);
    tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

ll query(int node, int l, int r, int ql, int qr) {
    if (l >= ql && r <= qr) return tree[node];

    pushdown(node, l, r);       // 分裂前还债

    int ans = 0;
    int mid = (l + r) / 2;
    if (ql <= mid) ans += query(node * 2, l, mid, ql, qr);
    if (qr > mid) ans += query(node * 2 + 1, mid + 1, r, ql, qr);
    return ans;
}

// 翻转 [ql, qr]（没有 val 参数）
void update(int node, int l, int r, int ql, int qr) {
    if (l >= ql && r <= qr) {
        tree[node] = (r - l + 1) - tree[node];
        lazy[node] ^= 1;
        return;
    }

    pushdown(node, l, r);

    int mid = (l + r) / 2;
    if (ql <= mid) update(node * 2, l, mid, ql, qr);
    if (qr > mid) update(node * 2 + 1, mid + 1, r, ql, qr);

    tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

int main() {
    memset(tree, 0, sizeof(tree));
    memset(lazy, 0, sizeof(lazy));

    cin >> n >> m;
    string s;
    cin >> s;                        // ★ 01 串按 string 读
    for (int i = 1; i <= n; i++) a[i] = s[i - 1] - '0';

    build(1, 1, n);

    while (m--) {
        int chose;
        cin >> chose;
        int ql, qr;
        cin >> ql >> qr;
        if (chose == 1) {
            cout << query(1, 1, n, ql, qr) << endl;
        } else {
            update(1, 1, n, ql, qr);
        }
    }
    return 0;
}
