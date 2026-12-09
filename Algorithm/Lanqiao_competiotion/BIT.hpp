//数组 a[]，两种操作交替出现：
//① 把 a[i] 加 x
//② 求 a[1] + a[2] + ... + a[i]

#include <iostream>
#include <vector>
using namespace std;

int tree[1000005];

//取出x最底的1
int lowbit(int x)
{
	return x & (-x);
}

//a[i]+=x;
void add(int i, int x,int maxval)
{
	while (i <= maxval)
	{
		tree[i] += x;
		i += lowbit(i);
	}
}

//sum(s[1]~[i])
int query(int i)
{
	int ret = 0;
	while (i > 0)
	{
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}
