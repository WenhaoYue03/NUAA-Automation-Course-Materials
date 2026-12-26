#include<iostream>
using namespace std;
int main()
{
	float x, y;
	cout << "输入两个坐标值" << endl;
	cin >> x >> y;
	if (x > 0 && y > 0)
		cout << "1" << endl;
	if (x > 0 && y < 0)
		cout << "4" << endl;
	if (x < 0 && y > 0)
		cout << "2" << endl; 
	if (x < 0 && y < 0)
		cout << "3" << endl;

}