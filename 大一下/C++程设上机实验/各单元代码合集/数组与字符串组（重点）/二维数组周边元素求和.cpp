# include <iostream>
using namespace std;
/*int sumBorder(int a[4][5], int n, int m)
{
	int i, j, s = 0;
	for (i = 0; i < n; i++)
		for (j = 0; j < m; j++)
			if (i == 0 || i == n - 1 || j == 0 || j == m - 1)
				s += a[i][j];
	return s;
}

int main()
{
	int a[4][5] = { 3,6,4,6,1,  8,3,1,3,2,  4,7,1,2,7,  2,9,5,3,3 };
	cout << "周边元素和等于 " << sumBorder(a, 4, 5) << endl;
	return 0;
}*/


int sumBorder(int a[4][5], int n, int m)
{
	int i, j, s1, s2, s;
	s1 = s2 = 0;
	for (i = 0; i < n; i++)
	{
		for (j = 0; j < m; j++)
		{
			s1 = s1 + a[i][j];
			if (i != 0 && i != n - 1 && j != 0 && j != m - 1)
				s2 = s2 + a[i][j];
		}

	}
	s = s1 - s2;

	return s;
}

int main()
{
	int a[4][5] = { 3,6,4,6,1,  8,3,1,3,2,  4,7,1,2,7,  2,9,5,3,3 };
	cout << "周边元素和等于 " << sumBorder(a, 4, 5) << endl;
	return 0;
}
