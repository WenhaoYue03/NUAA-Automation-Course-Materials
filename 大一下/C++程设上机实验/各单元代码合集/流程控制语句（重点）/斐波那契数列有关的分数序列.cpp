#include <iostream>
# include <cmath>
using namespace std;

int main()
{
	double sum, t, fm, fz, temp;
	int i;

	sum = 0, fz = 1, fm = 1;

	for (i = 1; i <= 20; i++)
	{
		t = fz / fm;
		sum += t;

		temp = fz;   
		fz = fz + fm;
		fm = temp;
	}

	cout << sum << endl;
	return 0;
}