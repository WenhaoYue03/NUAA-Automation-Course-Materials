#include<iostream>
using namespace std;
int main()
{
	/*int i, a, b, c;
	for (i = 100; i < 1000; i++)
	{
		a = i % 10;
		b = i / 10 % 10;
		c = i / 100;
		if (i == a * a * a + b * b * b + c * c * c)
			cout << i << endl;
	}
	return 0;*/
	int i, j, k, a;
	for (i = 1; i < 10; i++)
	{
		for (k = 0; k < 10; k++)
		{
			for (j = 0; j < 10; j++)
			{
				a = 100 * i + 10 * k + j;
				if (a == i * i * i + k * k * k + j * j * j)
					cout << a << endl;
			}
		}
	}
	return 0;
}