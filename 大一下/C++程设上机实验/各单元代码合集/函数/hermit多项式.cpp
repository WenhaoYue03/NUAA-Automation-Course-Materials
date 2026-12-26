#include<iostream>
using namespace std;
float her(int n, float x)
{
	if (n == 0)
		return 1;
	if (n == 1)
		return 2 * x;
	if (n >= 2)
		return 2 * x * her(n - 1, x) - 2 * (n - 1) * her(n - 2, x);
}
int main()
{
	float x; int n,i;
	cout << "输入一个实数x，一个整数n" << endl;
	cin >> x >> n;
	for (i = 0; i <= n - 1; i++)
	{
		cout << her(i, x) << endl;
	}
	return 0;
}