#include<iostream>
using namespace std;
void input(char a[100], int n)
{
	int i;
	for (i = 0; i < n; i++)
	{
		cin >> a[i];
	}
}
double aver(char a[], int n)
{
	int sum = 0;
	int i;
	for (i = 0; i < n; i++)
	{
		sum = sum + a[i];
	}
	return sum / n;
}
double stddev(char a[], int n)
{
	int sum1 = 0;
	int i = 0;
	for (i = 0; i < n; i++)
	{
		sum1 = (a[i] - aver(a, n)) * (a[i] - aver(a, n)) + sum1;
	}
	return sqrt((sum1 / n));
}
int main()
{
	char a[100];
	int n;
	cout << "输入一个整数n" << endl;
	cin >> n;
	input(a, n);
	cout << stddev(a, n) << endl;

}
