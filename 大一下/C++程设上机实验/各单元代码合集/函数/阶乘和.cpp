#include<iostream>
using namespace std;
int fact(int a)
{
	int t,i,sum;
	t = 1; sum = 0;
	for (i = 1; i <=a; i++)
	{
		t = t * i;
		sum = sum + t;
	}
	return sum;
}
int main()
{
	int n;
	cout << "输入整数n" << endl;
	cin >> n;
	cout << "阶乘和为：" << fact(n) << endl;
	return 0;
}