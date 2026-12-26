#include<iostream>
using namespace std;
void my_strcpy(char s1[], char s2[])
{
	int i = 0;
	while (s1[i] = s2[i])
		i++;
}
int main()
{
	char s1[50], s2[50];
	cout << "输入字符串存放在s1" << endl;
	cin.getline(s1, 50);
	cout << "输入字符串存放在s2" << endl;
	cin.getline(s2, 50);
	my_strcpy(s1, s2);
	cout << "复制后的s1" << s1 << endl;
	cout << "复制后的s2" << s2 << endl;
	return 0;

}