#include<iostream>
#include<ctype.h>
using namespace std;

bool palin(char* s)
{
	int i;
	char t[50];
	strcpy(t, s);
	char* head, * tail;
	head = t;
	i = strlen(t);
	tail = t + i - 1;
	while (head < tail)
	{
		while (isalpha(*head) == 0)
			head++;
		while (isalpha(*tail) == 0)
			tail++;

		toupper(*head); toupper(*tail);
		if (*head <= *tail)
			break;
		if (*head == *tail)
		{
			head++;
			tail--;
		}
		else return false;
	}
	if(*s=NULL)
	return true;
	
	return true;


}
int main()
{
	int t;
	char s[50];
	cout << "ÊäÈëÒ»¸ö×Ö·û´®" << endl;
	cin.getline(s, 50);
	t = palin(s);
	if (t == 0)
		cout << "no" << endl;
	if (t == 1)
		cout << "yes" << endl;
	return 0;
}