#include<iostream>
using namespace std;
void moveleft(int* a, int n)
{
	int t;
	int i = 0;
	t = *a;
	for (i = 1; i < n; i++)
	{
		*(a+i-1) = *(a+i) ;
	}
	*(a + i-1) = t;
}
void rotateleft(int* a, int n, int k)
{
	int i = 0;
	for (i = 0; i < k; i++)
	{
		moveleft(a, n);
	}
}
int main()
{
	int n;
	cout << "ÊäÈë×óÒÆÎ»Êý" << endl;
	cin >> n;
	int a[] = { 2,3,4,5,6,7,8,9 };
	rotateleft(a, 8,n);
	for (int i = 0; i < 8; i++)
	{
		cout << *(a + i) << endl;
	}
	return 0;
}
