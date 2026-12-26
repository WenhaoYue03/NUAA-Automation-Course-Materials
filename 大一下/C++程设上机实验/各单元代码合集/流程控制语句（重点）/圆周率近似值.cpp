#include<iostream>
using namespace std;
int main()
{
	float pi2=1,i;
	int  n;
	cout << "输入n的整数值" << endl;
	cin >> n;
	
	for (i = 1; i < n; i++)
	{
		
		pi2 *= 4.0 * i * i / ((2.0 * i - 1.0) * (2.0 * i + 1.0));
	}
	cout << pi2 << endl;
	return 0;
}