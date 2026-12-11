//有一个数组 a[]，反复做两件事：
//① 改一个数：a[i] += x
//② 求一段区间的和：a[l] + ... + a[r]

#pragma once
#include<iostream>
#include<vector>
using namespace std;

const int MAXN = 500005;
int a[MAXN];//原数组
long long tree[MAXN * 4];//4倍空间（P3374 的 n 到 5e5，区间和会超 int 用 long long）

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

	int mid = (l + r) / 2;
	long long ans = 0;
	if (ql <= mid) ans += query(node * 2, l, mid, ql, qr);
	if (qr > mid) ans += query(node * 2 + 1, mid + 1, r,ql,qr);

	return ans;
}

//任务:a[pos]+=val;
void update(int node,int l,int r, int pos, int val)
{
	if (l == r)
	{
		tree[node] += val;
		return;
	}
	int mid = (l + r) / 2;
	if (pos <= mid) update(node * 2, l, mid, pos, val);
	if (pos > mid) update(node * 2 + 1, mid + 1, r, pos, val);

	tree[node] = tree[node * 2] + tree[node * 2 + 1];//重新合并
}