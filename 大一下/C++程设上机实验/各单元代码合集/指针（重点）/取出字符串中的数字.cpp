#include<iostream>
using namespace std;
void getDigits(char* s1, char* s2)
{
	int i, j;
	for (i = j = 0; s1[i]!=0 ; i++)
	{
		if (s1[i] >= '0' && s1[i] <= '9')
		{
			s2[j] = s1[i];
			j++;
		}
		
	}
	s2[j] = '\0';
}
int main()
{
	char s1[50], s2[50];
	cout << "ÊäÈëÒ»¸ö×Ö·û´®" << endl;
	cin.getline(s1, 50);
	getDigits(s1, s2);
		cout << s2 << endl;
		return 0;
	
}