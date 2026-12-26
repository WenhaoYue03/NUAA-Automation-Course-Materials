#include<iostream>
using namespace std;
int main()
{
	double t=1.0,e=1.0;
	int i=1;
	while (t >= 1e-7)
	{
		t = t / i;
		e = e + t;
		i++;
	}
	cout << e << endl;
}