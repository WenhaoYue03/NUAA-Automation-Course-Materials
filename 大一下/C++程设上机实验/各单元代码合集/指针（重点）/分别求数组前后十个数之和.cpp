#include<iostream>
using namespace std;
int qiuhehanshu(int* a, int n)
{
	int i, s = 0;
	for (i = 0; i < n; i++)
	{
		s = s + *(a+i);
	}
	return s;
}
int main()
{
	int a[15] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
	int qian, hou;
	qian = qiuhehanshu(a, 10);
	hou = qiuhehanshu(&a[5], 10);
	cout << qian << endl;
	cout << hou << endl;
	return 0;
}