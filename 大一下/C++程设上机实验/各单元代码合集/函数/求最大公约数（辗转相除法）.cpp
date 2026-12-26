#include<iostream>
using namespace std;
int gcd(int x, int y)
{
	int r;
	while (r =x%y)
	{
		x = y;
		y = r;

	}
	return y;
}
int main()
{
	cout << gcd(24, 16) << endl;
	return 0;
}