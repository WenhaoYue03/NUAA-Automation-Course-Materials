#include<iostream>
using namespace std;
/*void print(int n)
{
	
	int i, j;
	for (i = 1; i <= n; i++)
	{
		for (j = 1; j <= i - 1; j++) 
			cout << ' ';

		for (j = 1; j <= n - i + 1; j++) 
			cout << '*';
		cout << '\n';
	}
}
*/
void print(int n)
{
	int i, j;
	for (i = 1; i <= n; i++)
	{
		for (j = 1; j <= n; j++)
		{
			if (i > j)
				cout << " ";
			else cout << "*";
		}
		cout << endl;
	}
}
int main()
{
	int n;
	cout << "输入任意整数n" << endl;
	cin >> n;
	print(n);
	return 0;
}