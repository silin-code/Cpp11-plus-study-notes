// ============================================================
// LC 307 区域和检索 - 数组可修改 —— 线段树版
// ------------------------------------------------------------
// 考点：线段树（单点赋值 + 区间查询）
// 复杂度：构造 O(n)，update / sumRange 均 O(log n)
// 日期：2026-12-12（昨天学线段树，今天用同一骨架重写 LC307）
// ------------------------------------------------------------
// 题意：
//   实现 NumArray：
//       NumArray(nums)         初始化
//       update(i, val)         把 nums[i] 改成 val（不是加！）
//       sumRange(l, r)         返回 nums[l..r] 的和
//
//     NumArray([1,3,5])
//     sumRange(0,2) = 9
//     update(1,2)             -> [1,2,5]
//     sumRange(0,2) = 8
//
// ============================================================
// 【和 BIT 版对比】
// ============================================================
//              线段树版            BIT 版
//   代码量      ~50 行              25 行
//   区间查询    直接查              两个前缀相减
//   单点改      O(log n)            O(log n)
//   下标        1-based（内部）      1-based（内部）
//
//   两者都能过，线段树代码长但更通用（以后加区间改、区间最值不用换结构）。
//
// ============================================================
// 【★ 本次踩的三个 bug】
// ============================================================
//   ① query 的完全包含条件写反
//        if (ql >= l && qr <= r) return tree[node];     // ✗
//      这是"查询区间 ⊂ 当前区间"，此时【不能】直接返回，还要往下找。
//
//      正确：if (ql <= l && r <= qr) return tree[node];
//            "当前区间 ⊂ 查询区间" 才能直接返回 tree[node]。
//
//      反例：当前 [1,4]，查询 [2,3]
//            ql=2>=1 且 qr=3<=4 成立 -> 直接返回整个 [1,4] 的和，多算了 a[1]、a[4]。
//
//   ② 右子树的递归参数把 r 写成 l
//        query(node*2+1, mid+1, l, ql, qr);     // ✗
//      应为
//        query(node*2+1, mid+1, r, ql, qr);     // ✓
//      写成 l 会让区间变成 [mid+1, l]（左端点 > 右端点），递归乱掉。
//
//   ③ update 的语义
//      力扣的 update 是"改成 val"，不是"加 val"。
//      两种正确写法：
//          A. 叶子 tree[node] = val，回程重合并          （本文件用的）
//          B. 算 diff = val - nums[i]，叶子 tree[node] += diff，需存原数组
//      写成本文件那样（直接赋值）更简洁，省一个 nums 成员。
//
// ============================================================
// 【★ 下标映射（力扣 0-based -> 线段树 1-based）】
// ============================================================
//   a.assign(n+1, 0);
//   for (int i = 0; i < n; i++) a[i+1] = nums[i];
//   build(1, 1, n);
//
//   update(index, val)     ->  uupdate(1, 1, n, index + 1, val)
//   sumRange(left, right)  ->  query(1, 1, n, left + 1, right + 1)
//
//   ★ 三个地方都要 +1，漏一个就对不上。
//
// ============================================================
// 【★ tree 开多大】
// ============================================================
//   tree.assign(n * 4 + 1, 0);
//
//   LC 307 的 n ≤ 3×10⁴，4n ≈ 1.2×10⁵。
//   ★ 必须是 4n，不是 2n（n 不是 2 的幂时编号会跳过 2n）。
//   ★ 用 vector 而不是类内固定数组，因为力扣会创建多个实例。
//
// ============================================================
// 【★ 边界：n = 0】
// ============================================================
//   本代码 build(1, 1, 0) 在 n=0 时会出问题（l > r，mid=0，无限递归）。
//   力扣的用例 n ≥ 1，所以能过。
//   要稳妥可加：if (n > 0) build(1, 1, n);
//
// ============================================================
// 【验证】
// ============================================================
//   [1,3,5]       sumRange(0,2)=9  -> update(1,2) -> 8 -> sumRange(0,0)=1
//   [0,9,5,7,3]   sumRange(0,4)=24, (1,3)=21  -> update(2,1) -> (0,4)=20
//   [1]           sumRange(0,0)=1  -> update(0,100) -> 100
// ============================================================

class NumArray {
public:
    void build(int node, int l, int r) {
        if (l == r) {
            tree[node] = a[r];
            return;
        }
        int mid = (l + r) / 2;
        build(node * 2,     l,     mid);
        build(node * 2 + 1, mid+1, r  );
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    int query(int node, int l, int r, int ql, int qr) {
        if (ql <= l && qr >= r) return tree[node];       // ★ 当前区间 ⊂ 查询区间

        int mid = (l + r) / 2;
        int ans = 0;
        if (ql <= mid) ans += query(node * 2,     l,     mid, ql, qr);
        if (qr >  mid) ans += query(node * 2 + 1, mid+1, r,   ql, qr);   // ★ r 不是 l
        return ans;
    }

    // 把位置 pos 的值直接【改成】 val
    void uupdate(int node, int l, int r, int pos, int val) {
        if (l == r) {
            tree[node] = val;                 // ★ 直接赋值，不用 diff
            return;
        }
        int mid = (l + r) / 2;
        if (pos <= mid) uupdate(node * 2,     l,     mid, pos, val);
        else            uupdate(node * 2 + 1, mid+1, r,   pos, val);

        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    NumArray(vector<int>& nums) {
        n = nums.size();
        a.assign(n + 1, 0);
        tree.assign(n * 4 + 1, 0);            // ★ 4n

        for (int i = 0; i < n; i++)
            a[i + 1] = nums[i];               // 0-based -> 1-based

        if (n > 0) build(1, 1, n);
    }

    void update(int index, int val) {
        uupdate(1, 1, n, index + 1, val);
    }

    int sumRange(int left, int right) {
        return query(1, 1, n, left + 1, right + 1);
    }

private:
    vector<int> a;
    int n;
    vector<int> tree;
};
