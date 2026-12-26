#include<iostream>
using namespace std;
int gcd(int x, int y)
{
	while (x != y)
	{
		if (x > y)
			x = x - y;
		else
			y = y - x;
	}
	return y;
}
int main()
{
	cout << gcd(32, 16) << endl;
	return 0;
}