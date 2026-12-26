#include<iostream>
using namespace std;
int fact(int a)
{
	int t, i;
	t = 1;
	for (i = 1; i <= a; i++)
	{
		t = t * i;
		
	}
	return t;
}
int com(int m, int r)
{
	int a, b, c,d;
	
	a = fact(m);
	b = fact(r);
	c = fact(m-r);
	return a / (b *c);
}
int main()
{
	cout << com(4, 2) << endl;
	cout << com(6, 4) << endl;
	cout << com(8, 7) << endl;
	return 0;
}