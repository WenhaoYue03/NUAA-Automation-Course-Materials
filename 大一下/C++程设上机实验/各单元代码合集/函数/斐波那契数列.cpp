#include<iostream>
using namespace std;
int fib(int n)
{
	if (n == 1 || n == 2)
		return 1;
	else
		return fib(n - 1) + fib(n - 2);

}
int main()
{
	int n;
	cout << "输入一个整数" << endl;
	cin >> n;
	int i;
	for (i = 1; i <= n; i++)
	{
		cout << fib(i) << endl;
	}
	return 0;
}