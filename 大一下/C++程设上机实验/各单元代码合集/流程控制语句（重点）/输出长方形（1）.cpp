#include<iostream>
using namespace std;
int main()
{
	int m, n;
	cout << "输入两个不小于2的m,n" << endl;
	cin >> m >> n;
	int i, j;
	for (i = 1; i <= n; i++)  
		cout << '*';
	cout << '\n';

	for (i = 2; i <= n - 2; i++)
	{
		cout << '*';            

		for (j = 1; j <= n - 2; j++)  
			cout << ' ';

		cout << '*' << '\n';   

	}

	for (i = 1; i <= n; i++)  
		cout << '*';
	cout << '\n';
	return 0;
}