#include<iostream>
#include<ctype.h>
using namespace std;
void filter(char* p)
{
	int i,j=0;
	for (i = 0; p[i] != '\0'; i++)
	{
		isalpha(p[i]);
		if (isalpha(p[i]) > 0)
		{
			p[j] = p[i];
			toupper(p[j]);
			j++;
		}
	}
}
bool palin(char* s)
{
	int i;
	char t[50];
	strcpy(t, s);
	filter(t);
	char* head, * tail;
	head = t;
	i=strlen(t);
	tail = t + i-1;
	while( head < tail)
	{
		{
			if (*head != *tail)
			
			return false; }
		if (*head == *tail)
		head++;
		tail--;
	}
	return true;
	
}
int main()
{
	int t;
	char s[50];
	cout << "ÊäÈëÒ»¸ö×Ö·û´®" << endl;
	cin.getline(s, 50);
	t=palin(s);
	if (t == 0)
		cout << "no" << endl;
	if (t == 1)
		cout << "yes" << endl;
	return 0;
}