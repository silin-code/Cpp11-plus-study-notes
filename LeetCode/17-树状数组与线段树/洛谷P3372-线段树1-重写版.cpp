// ============================================================
// 洛谷 P3372 【模板】线段树 1 —— 不看笔记重写版
// ------------------------------------------------------------
// 背景：12-15 写过一版（SegmentTree.hpp，41cf275），
//       12-16 不看代码从零重写，重写后又暴露 2 个 bug。
// 复杂度：build O(n)，区间改/查 O(log n)
// 日期：2026-12-16（重写 AC）
// ------------------------------------------------------------
// 题意：
//   a[1..n]，操作：
//     1 x y k    [x, y] 每个数 +k
//     2 x y      输出 [x, y] 的和
//
//   样例：5 5 / 1 5 4 2 3 / 2 2 4 / 1 2 3 2 / 2 3 4 / 1 1 5 1 / 2 1 4
//   输出：11 / 8 / 20
//
//   约束：n, m ≤ 5×10⁵
//
// ============================================================
// 【★ 重写后暴露的两个 bug（都是"能过样例、大数才炸"）】
// ============================================================
//   ① update 的 val 用 int
//        void update(..., int val)       // ✗
//        tree[node] += val * (r - l + 1);
//        -> 两个 int 相乘先按 int 算，再赋给 long long，已经溢出
//
//      实测 n=2, k=2×10⁹：
//          期望 4000000000
//          输出 -294967296            <- 4e9 溢出成负数
//
//      改为 long long val 后：4000000000 ✓
//
//   ② 数组大小只够 n=10⁵
//        long long tree[400010];         // 4n 只够 1e5
//        long long a[100010];
//      实测 n=200000 全 1：
//          Segmentation fault
//      ★ P3372 的 n ≤ 5×10⁵ -> tree/lazy 要 4×5×10⁵ = 2×10⁶
//      改为 a[500005] / tree[2000010] / lazy[2000010] 后：
//          n=200000 -> 200000 ✓
//          n=500000 全 +1e9 -> 500000000500000000 ✓
//
//   ★ 教训：long long 数组不代表中间计算是 long long
//           凡是"输入数 × 长度"的算式，那个输入数必须 long long 读入
//
// ============================================================
// 【结构】
// ============================================================
//   lazy[node] = "node 管的这段每个元素已加了 x，但孩子的 tree 还没加"
//
//   一致性：tree[node] 永远对（含本节点 lazy）
//           孩子可能是旧的，差 = lazy[父]
//           -> 要读孩子，先 pushdown
//
//   update 完全覆盖 -> tree += val×长度, lazy += val, return
//   update 分裂前   -> pushdown
//   query  分裂前   -> pushdown
//
//   ★ pushdown 左孩子个数 mid-l+1（含 mid），右 r-mid
//   ★ 孩子的 lazy 也要 += pay
//
// ============================================================
// 【验证】
// ============================================================
//   官方样例 11/8/20 ✓
//   n=2 k=2e9 -> 4000000000 ✓
//   n=200000 全1 查全段 -> 200000 ✓
//   n=500000 全+1e9 查全段 -> 500000000500000000 ✓
// ============================================================

#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int n, m;
long long tree[2000010];
long long lazy[2000010];
long long a[500005];

void pushdown(int node, int l, int r)
{
	if (lazy[node] == 0) return;
	ll pay = lazy[node];
	int mid = (l + r) / 2;

	tree[node * 2] += pay * (mid - l + 1);
	lazy[node * 2] += pay;

	tree[node * 2 + 1] += pay * (r - mid);
	lazy[node * 2 + 1] += pay;

	lazy[node] = 0;
}

void build(int node, int l, int r)
{
	if (l == r)
	{
		tree[node] = a[r];
		return;
	}
	int mid = (r + l) / 2;
	build(node * 2, l, mid);
	build(node * 2 + 1, mid + 1, r);
	tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

ll query(int node, int l, int r, int ql, int qr)
{
	if (l >= ql && r <= qr)
	{
		return tree[node];
	}
	pushdown(node, l, r);
	int mid = (l + r) / 2;
	ll ans = 0;
	if (ql <= mid) ans += query(node * 2, l, mid, ql, qr);
	if (qr > mid) ans += query(node * 2 + 1, mid + 1, r, ql, qr);
	return ans;
}

void update(int node, int l, int r, int ql, int qr, long long val)
{
	if (l >= ql && r <= qr)
	{
		tree[node] += val * (r - l + 1);
		lazy[node] += val;
		return;
	}
	pushdown(node, l, r);
	int mid = (l + r) / 2;
	if (ql <= mid) update(node * 2, l, mid, ql, qr, val);
	if (qr > mid) update(node * 2 + 1, mid + 1, r, ql, qr, val);
	tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

int main()
{
	memset(tree, 0, sizeof(tree));
	memset(lazy, 0, sizeof(lazy));
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	build(1, 1, n);
	while (m--)
	{
		int chose;
		cin >> chose;
		if (chose == 1)
		{
			ll ql, qr, val;
			cin >> ql >> qr >> val;
			update(1, 1, n, ql, qr, val);
		}
		if (chose == 2)
		{
			int ql, qr;
			cin >> ql >> qr;
			cout << query(1, 1, n, ql, qr) << endl;
		}
	}
	return 0;
}
