#include<iostream>
using namespace std;
int main()
{
	char score;
	cout << "ÇëÊäÈë¿¼ºËµÈ¼¶A~E" << endl;
	cin >> score;
	switch (score)
	{
	case 'a':
	case'A':cout << "90~100" << endl;
		break;
	case 'b':
	case'B':cout << "80~89" << endl; break;
	case 'c':
	case'C':cout << "70~79" << endl; break;
	case 'd':
	case'D':cout << "60~69" << endl; break;
	case 'e':
	case'E':cout << "0~59" << endl; break;
	default:cout << "error" << endl;
	}
	return 0;
}