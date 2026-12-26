#include<iostream>
using namespace std;
int main()
{
	float x,y;
	cout << "ÇëÊäÈëxµÄÖµ" << endl;
	cin >> x;
	if (x < 1)
		y = x * x;
	if (x >= 1 && x < 10)
		y = 3 * x - 2;
	if (x >= 10)
		y = x * x * x - 10 * x * x + 28;
	cout << y;
	return 0;

}