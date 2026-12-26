#include<iostream>
#include<cstring>
using namespace std;
void swap(char*p1, char*p2)
{
	char t[100];
	strcpy(t, p1);
	strcpy(p1, p2);
	strcpy(p2, t);
}
int main()
{
	char str1[100], str2[100], str3[100];
	cout << "输入三个不含空格的单词" << endl;
	cin.getline(str1, 80);
	cin.getline(str2, 80);
	cin.getline(str3, 80);
	strcmp(str1, str2);
	strcmp(str1, str3);
	strcmp(str2, str3);
	if (strcmp(str1, str2)>0)
		swap(str1, str2);
	if (strcmp(str1, str3) > 0)
		swap(str1, str3);
	if (strcmp(str2, str3) > 0)
		swap(str2, str3);
	cout << str1 << endl << str2 << endl << str3 << endl;
}