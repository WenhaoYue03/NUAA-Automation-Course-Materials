#include<iostream>
#include<fstream>
using namespace std;
int main()
{
	int a[100], b[100];
	ifstream inw1("w1.txt"); ifstream inw2("w2.txt");
	ofstream out("w3.txt");
	if (!inw1.is_open())
	{
		cout << "输入文件w1打开失败" << endl;
		return 1;
	}if (!inw2.is_open())
	{
		cout << "输入文件w2打开失败" << endl;
		return 1;
	}
	if (!out.is_open())
	{
		cout << "输出文件w3打开失败" << endl;
		return 1;
	}
	int i, j, m, n;
	i = 0, j = 0;
	while (inw1 >> a[i])
	{
		i++;
	}
	m = i;
	while (inw2 >> b[j])
	{
		j++;
	}
	n = j;
	
	i = 0; j = 0;
	while (i < m && j < n)
	{
		if (a[i] <= b[j])   out << a[i++] << "  ";
		else out << b[j++] << "  ";
	}

	while (i < m)
		out << a[i++] << "  ";

	while (j < n)
		out << b[j++] << "  ";
	inw1.close();
	inw2.close();
	out.close();
	return 0;
}