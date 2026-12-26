#include<iostream>
using namespace std;
void pr_rev(int x)
{
	if (x > 0)
	{
		cout << x % 10;
		pr_rev(x / 10);
	}
}
int main()
{
	int m;
	cout << "输入一个整数" << endl;
	cin >> m;
	pr_rev(m);
	return 0;
}