// ============================================================
// 洛谷 P3372 【模板】线段树 1 —— lazy 标记版
// ------------------------------------------------------------
// 考点：线段树 + lazy（区间加 + 区间和）
// 复杂度：build O(n)，区间改 O(log n)，区间查 O(log n)
// 日期：2026-12-15（SegmentTree.hpp 加 lazy 后首次通过）
// ------------------------------------------------------------
// 题意：
//   a[1..n]，两种操作：
//       1 x y k   把 [x, y] 每个数都加上 k
//       2 x y     输出 [x, y] 每个数的和
//
//   样例：
//     5 5
//     1 5 4 2 3
//     2 2 4          -> 5+4+2 = 11
//     1 2 3 2        -> a[2..3] += 2 -> [1,7,6,2,3]
//     2 3 4          -> 6+2 = 8
//     1 1 5 1        -> 全 +1 -> [2,8,7,3,4]
//     2 1 4          -> 2+8+7+3 = 20
//
//   输出：11 / 8 / 20
//
//   约束：n ≤ 5×10⁵，m ≤ 5×10⁵
//
// ============================================================
// 【lazy 是什么（一句话）】
// ============================================================
//   lazy[node] = "node 管的这段，每个元素已经加了 x，但孩子的 tree 还没加"
//
//   一致性规则：
//       tree[node] 永远是对的（含本节点 lazy）
//       孩子的 tree 永远可能是旧的（不含父 lazy）
//       差多少 = lazy[父]
//       ->  要读孩子，就先 pushdown
//
// ============================================================
// 【三个函数怎么分工】
// ============================================================
//   pushdown(node, l, r)  ->  把 lazy[node] 付给两个孩子
//   update(ql, qr, val)   ->  完全覆盖就 tree += val×个数、lazy += val；
//                             否则先 pushdown 再分裂
//   query(ql, qr)         ->  完全覆盖直接返回 tree；
//                             否则先 pushdown 再分裂
//
//   ★ 只有"准备往孩子走"时才 pushdown（完全覆盖的分支不需要）
//
// ============================================================
// 【pushdown 的 4 行（最值钱）】
// ============================================================
//   pay = lazy[node];
//   mid = (l + r) / 2;
//   tree[node*2]     += pay * (mid - l + 1);   lazy[node*2]     += pay;
//   tree[node*2 + 1] += pay * (r - mid);       lazy[node*2 + 1] += pay;
//   lazy[node] = 0;
//
//   ★ 左孩子个数是 mid - l + 1（含 mid），右孩子是 r - mid
//   ★ 孩子的 lazy 也必须 += pay（否则债在中间断掉，更深的叶子永远拿不到）
//
// ============================================================
// 【本次（12-15）踩的两处】
// ============================================================
//   ① pushdown 右孩子写成：
//          tree[node*2+1] += pay;        // ✗ 又加了一次 tree
//      应为 lazy[node*2+1] += pay;
//      后果：右孩子的和加了两次，而且它的账没记 -> 再往下取就错
//
//   ② pushdown 定义在 query/update 之后
//      -> 需要前向声明（或把定义挪到前面）
//
// ============================================================
// 【验收】
// ============================================================
//   pushdown 手动设值（tree[1]+=40, lazy[1]=10 后 pushdown(1,1,4)）：
//       tree[2]=24 lazy[2]=10
//       tree[3]=32 lazy[3]=10
//       lazy[1]=0
//       tree[4..7] 不变
//
//   P3372 官方样例：11 / 8 / 20 ✓
// ============================================================

#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 500005;
int n, m;
int a[MAXN];
long long tree[MAXN * 4];
long long lazy[MAXN * 4];          // 每个节点欠孩子的增量

void build(int node, int l, int r) {
    if (l == r) { tree[node] = a[l]; return; }
    int mid = (l + r) / 2;
    build(node * 2,     l,     mid);
    build(node * 2 + 1, mid+1, r  );
    tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

void pushdown(int node, int l, int r) {
    if (lazy[node] == 0) return;

    long long pay = lazy[node];
    int mid = (l + r) / 2;

    // 左孩子 node*2，管 [l, mid]，共 mid-l+1 个元素
    tree[node * 2]     += pay * (mid - l + 1);
    lazy[node * 2]     += pay;

    // 右孩子 node*2+1，管 [mid+1, r]，共 r-mid 个元素
    tree[node * 2 + 1] += pay * (r - mid);
    lazy[node * 2 + 1] += pay;

    lazy[node] = 0;
}

long long query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tree[node];

    pushdown(node, l, r);                      // ★ 要分裂，先还债

    int mid = (l + r) / 2;
    long long ans = 0;
    if (ql <= mid) ans += query(node * 2,     l,     mid, ql, qr);
    if (qr >  mid) ans += query(node * 2 + 1, mid+1, r,   ql, qr);
    return ans;
}

void update(int node, int l, int r, int ql, int qr, long long val) {
    // 完全覆盖：只记账，不往下走
    if (ql <= l && r <= qr) {
        tree[node] += val * (r - l + 1);
        lazy[node] += val;
        return;
    }

    pushdown(node, l, r);                      // ★ 要分裂，先还债
    int mid = (l + r) / 2;
    if (ql <= mid) update(node * 2,     l,     mid, ql, qr, val);
    if (qr >  mid) update(node * 2 + 1, mid+1, r,   ql, qr, val);

    tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    build(1, 1, n);

    while (m--) {
        int op, x, y;
        scanf("%d %d %d", &op, &x, &y);
        if (op == 1) {
            long long k;
            scanf("%lld", &k);
            update(1, 1, n, x, y, k);
        } else {
            printf("%lld\n", query(1, 1, n, x, y));
        }
    }
    return 0;
}
