#include<iostream>
using namespace std;
int main()
{
	int a, b, c;
	cout << "请输入任意三个整数" << endl;
	cin >> a >> b >> c;
	if (a < b && b < c)  cout << a << '\t' << b << '\t' << c << endl;

	if (a < c && c < b)  cout << a << '\t' << c << '\t' << b << endl;

	if (b < a && a < c)  cout << b << '\t' << a << '\t' << c << endl;

	if (b < c && c < a)  cout << b << '\t' << c << '\t' << a << endl;

	if (c < a && a < b)  cout << c << '\t' << a << '\t' << b << endl;

	if (c < b && b < a)  cout << c << '\t' << b << '\t' << a << endl;
	return 0;
}