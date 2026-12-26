#include<iostream>
using namespace std;

void interCross(char s1[20], char s2[20], char s3[20])
{
	int i = 0, j = 0, k = 0;

	while (s1[i] && s2[j])
	{
		s3[k++] = s1[i++];
		s3[k++] = s2[j++];
	}



	s3[k] = '\0';
}
int main()
{
	char s1[10], s2[10], s3[20];
	cout << "输入第一个字符串：";
	cin.getline(s1, 10);
	cout << "输入第二个字符串：";
	cin.getline(s2, 10);

	interCross(s1, s2, s3);

	cout << "串 " << s1 << " 和串 " << s2 << " 交叉复制后的串是: " << s3 << endl;
	return 0;
}
