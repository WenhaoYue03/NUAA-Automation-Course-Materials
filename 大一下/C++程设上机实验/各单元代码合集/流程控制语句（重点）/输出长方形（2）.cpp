#include<iostream>
using namespace std;
int main()
{
	int i, j, m, n;
	cout << "输入不小于2的行数m和列数n" << endl;
	cin >> m >> n;
	for (i = 1; i <= m; i++)
	{
		for (j = 1; j <= n; j++)
		{
			if (i == 1 || i == m || j == 1 || j == n)
				cout << "*";
			else cout << " ";
		}
		cout << endl;
	}
	return 0;
}