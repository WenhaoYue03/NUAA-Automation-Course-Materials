#include<iostream>
using namespace std;
int qiuchangdu(char* s)
{
	int n=0;
	while ( *s  != '\0')
	{
		s++;
		n++;
	}
	return n;
}
int main()
{
	int n;
	char s[50];
	cout << "ÊäÈëÒ»¸ö×Ö·û´®" << endl;
	cin.getline(s, 50);
	n=qiuchangdu(s);
	cout << n << endl;
	return 0;
}