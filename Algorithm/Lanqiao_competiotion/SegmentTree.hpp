//有一个数组 a[]，反复做两件事：
//① 改一个数：a[i] += x
//② 求一段区间的和：a[l] + ... + a[r]

#pragma once
#include<iostream>
#include<vector>
using namespace std; 

constexpr int MAXN = 500005;
int a[MAXN];//原数组
long long tree[MAXN * 4];//4倍空间（P3374 的 n 到 5e5，区间和会超 int 用 long long）
long long lazy[MAXN * 4];//lazy[node]:node 这个节点管的所有元素，每个还要加多少

void pushdown(int node, int l, int r);//前向声明（定义在文件末尾）

//node = 要填哪个格子（tree[node]）
//l, r = 这个格子管 a 的哪一段
//tree[1] = a[1] + a[2] + a[3] + a[4] = 16
//tree[2] = a[1] + a[2] = 4
//tree[3] = a[3] + a[4] = 12
//tree[4] = a[1] = 1
//tree[5] = a[2] = 3
//tree[6] = a[3] = 5
//tree[7] = a[4] = 7
void build(int node, int l, int r)
{
	if (l == r)
	{
		tree[node] = a[l];
		return;
	}
	int mid = (l + r) / 2;
	build(node * 2, l, mid);//左孩子[l,mid]
	build(node * 2 + 1, mid + 1, r);//右孩子[mid+1,r];

	tree[node] = tree[node * 2] + tree[node * 2 + 1];//左右孩子填完,填自己
}

//node, l, r = 当前在看哪个格子、它管哪一段
//ql, qr = 要查的范围
//返回a[ql]+...+a[qr]
long long query(int node, int l, int r, int ql, int qr)
{
	if (ql <= l && r <= qr) return tree[node];

	pushdown(node, l, r);

	int mid = (l + r) / 2;
	long long ans = 0;
	if (ql <= mid) ans += query(node * 2, l, mid, ql, qr);
	if (qr > mid) ans += query(node * 2 + 1, mid + 1, r,ql,qr);

	return ans;
}

//任务:a[pos]+=val;
//版本一:单点+val
//void update(int node,int l,int r ,int pos, int val)
//{
//	if (l == r)
//	{
//		tree[node] += val;
//		return;
//	}
//	int mid = (l + r) / 2;
//	if (pos <= mid) update(node * 2, l, mid, pos, val);
//	if (pos > mid) update(node * 2 + 1, mid + 1, r, pos, val);
//
//	tree[node] = tree[node * 2] + tree[node * 2 + 1];//重新合并
//}

//版本二:把ql到qr之间的元素都+val

void update(int node, int l, int r, int ql, int qr, long long val)
{
	//完全覆盖,整段区间都在范围内
	if (ql <= l && r <= qr)
	{
		tree[node] += val * (r - l + 1);//每个元素+val
		lazy[node] += val;//记账
		return;
	}

	//分裂
	pushdown(node, l, r);
	int mid = (l + r) / 2;
	if (ql <= mid) update(node * 2, l, mid, ql, qr, val);
	if (qr > mid) update(node * 2 + 1, mid + 1, r, ql, qr, val);

	tree[node] = tree[node * 2] + tree[node * 2 + 1];
}
void pushdown(int node, int l, int r)
{
	if (lazy[node] == 0) return;

	long long pay = lazy[node];
	int mid = (l + r) / 2;

	//左孩子node*2,管理[l,mid],一个mid-l+1个元素
	tree[node * 2] += pay * (mid - l + 1);
	lazy[node * 2] += pay;

	//右孩子node*2+1,管[mid+1,r]一共r-mid个元素
	tree[node * 2 + 1] += pay * (r - mid);
	lazy[node * 2 + 1] += pay;

	lazy[node] = 0;
}