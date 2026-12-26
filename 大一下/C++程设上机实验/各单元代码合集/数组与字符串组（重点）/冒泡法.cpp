#include<iostream>
using namespace std;
void buble(int a[], int n)
{
	int i, j,t;
	for (i = 0; i < n-1; i++)
	{
		for (j = 0; j < n - i - 1;j++)
		{
			if (a[j] > a[j+1])
			{
				t = a[j];
				a[j] = a[j+1];
				a[j + 1] = t;
			}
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
	buble(a, 6);
	for (i = 0; i < 6; i++)
		cout << a[i];
	return 0;
}