#include<iostream>
using namespace std;

void exchange(int*p1, int*p2)
{
	int t;
	t = *p1;
	*p1 = *p2;
	*p2 = t;
}
int main()
{
	int a, b, c;
	cout << "输入三个整数 a,b,c" << endl;
	cin >> a >> b >> c;
	if (a > b)
		exchange(&a, &b);
	if (a > c)
		exchange(&a, &c);
	if (b > c)
		exchange(&b, &c);
	cout << "a=" << a << endl;
	cout << "b=" << b << endl;
	cout << "c=" << c << endl;
	return 0;
}
