#include<iostream>
using namespace std;
int main()
{
	int i;
	int* p;
	int a[10];
	p = a;
	cout << "输入十个整数进入数组" << endl;
	for ( i=0; i< 10; i++)
	{
		cin >> a[i];
	}
	int min = *p;
	for (i=0;i< 10; i++)
	{
		cout << *(p + i) << endl;
		if (*(p + i) < min)
		{
			min = *(p + i);
		}
	}
	cout << "最小值为：" << min << endl;
	return 0;
}