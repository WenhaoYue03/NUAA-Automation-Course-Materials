#include<iostream>
using namespace std;
void reverse(char s[])
{
	int i=0, j=0;
	char c;
	while (s[i] != '\0')
	{
		j++;
		i++;
	}
	j = j - 1;
	for (i = 0; i < j; i++, j--)
	{
		c = s[i];
		s[i] = s[j];
		s[j] = c;
	}
}
int main()
{
	char s[20];
	cout << "输入一个字符串" << endl;
	cin.getline(s, 20);
	reverse(s);
	cout << "逆向存放的s" << s << endl;
	return 0;

}