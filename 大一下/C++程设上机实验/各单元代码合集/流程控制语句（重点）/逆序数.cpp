#include<iostream>
using namespace std;
int main()
{
	int i, a, b, c, d,e=0;
	for (i = 1000; i < 10000; i++)
	{
		a = i % 10;
		b = i / 10 % 10;
		c = i / 100 % 10;
		d = i / 1000;
		if (a == d && c == b)
		{
			cout << i << endl;
			e++;
			if (i % 6 == 0)
			{
				cout << endl;
			}
		}
	}
	cout << e << endl;
	return 0;
}