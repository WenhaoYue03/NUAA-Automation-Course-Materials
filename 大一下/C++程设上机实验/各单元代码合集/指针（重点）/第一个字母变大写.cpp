#include<iostream>
using namespace std;
bool isletter(char s)
{
	if ((s >= 'a' && s <= 'z')||(s>='A'&&s<='Z'))
		return true;
	else return false;
}
char toupper(char s)
{
	if (s >= 'a' && s <= 'z')
		return s - 32;
	else return s;
}
void firstupper(char* s)
{
	int i = 0;
	while (s[i] != '\0')
	{
		while (!isletter(s[i]) && s[i] != '\0')
			i++;
		if (s[i] != '\0')
		{
			s[i] = toupper(s[i]);
			i++;
		}
		//while (isletter(s[i]) && s[i] != '\0')
			//i++;
	}
		
}
int main()
{
	char c[80] = "there are five apples in the basket.";
	firstupper(c);
	cout << c << endl;
	return 0;
}
