#include<iostream>
using namespace std;
#define N 4
void fsum(int a[N][N], int i, int j, int b[2])
{
	int k;
	b[0] = b[1] = 0;
	for (k = 0; k < N; k++)
	{
		b[0] = b[0] + a[i][k];
		b[1] = b[i] + a[k][j];
	}
}
int main()
{
	int i, j, b[2];
	int a[4][4] = { 3,6,4,6, 8,3,1,3, 4,7,1,2, 2,9,5,3 };
	cout << "输入行数和列数" << endl;
	cin >> i >> j;
	fsum(a, i, j, b);
	cout << b[0] << endl;
	cout << b[1] << endl;
	return 0;
}