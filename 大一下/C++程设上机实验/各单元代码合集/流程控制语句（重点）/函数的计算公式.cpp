#include<iostream>
using namespace std;
int main()
{
	double t, x, a,n=1;
	
	cout << "x的区间为0.1~0.7" << endl;
	cin >> x;
	t = x;
	a = 0;
	while (fabs(t) >=1e-7)
	{
		a = a + t;
		t = t * (-1) * (2 * n - 1) / (2 * n) * x * x * (2 * n - 1) / (2 * n + 1);
		
		n++;
	}
	cout << a << endl;
	return 0;
}