#include<iostream>
using namespace std;
void select(int a[], int n)
{
	int i, j, p, t;
	for (i = 0; i < n - 1; i++)
	{
		p = i;
		for (j = i+1; j < n; j++)
			if (a[j] < a[p])
				p = j;
		if (p != i)
		{
			t = a[p]; a[p] = a[i]; a[i] = t;
		}
	}
}
int main()
{
	int i;
	int  a[6];
	for (i = 0; i < 6; i++)
	{
		cin >> a[i];
	}
	select(a, 6);
	for (i = 0; i < 6; i++)
		cout << a[i];
	return 0;
}