#include<iostream>
using namespace std;
int main()
{
	char c[50];
	int dx_letter = 0, xx_letter = 0, digit = 0, space = 0, other = 0, i;
	cin.getline(c, 50);
	for (i = 0; c[i] != 0; i++)
	{
		if (c[i] >= 'A' && c[i] <= 'Z') dx_letter++;
		else if (c[i] >= 'a' && c[i] <= 'z') xx_letter++;
		else if (c[i] >= '0' && c[i] <= '9') digit++;
		else if (c[i] == ' ') space++;
		else  other++;
	}
	cout << dx_letter << endl;
	cout << xx_letter << endl;
	cout << digit << endl;
	cout << space << endl;
	cout << other << endl;
	return 0;

}