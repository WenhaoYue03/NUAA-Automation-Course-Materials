# include <iostream>
using namespace std;

int deleteElement(int a[10], int n, int x)
{
	int i, j; //n存放数组中剩余元素个数

	for (i = 0; i < n; i++)  //9 5 6 7 8 5
	{
		if (a[i] == x)
		{
			for (j = i + 1; j < n; j++) //从位置 i+1 开始每个数向前移动一个位置
				a[j - 1] = a[j];
			n--;
			i--;  //保证 i 不变
		}
	}
	return n;
}

void output(int a[], int n)
{
	for (int i = 0; i < n; i++)
		cout << a[i] << '\t';
	cout << endl;
}


int main()
{
	int a[6] = { 9,5,6,7,8,5 }, k, m, i;//m存放删除元素后所剩元素的个数,k存放将要删除的元素

	cout << "删除前的数组 ：" << endl;
	output(a, 6);

	cout << "输入要删除的元素：";
	cin >> k;

	m = deleteElement(a, 6, k);
	cout << "元素 " << k << " 已被删除。" << endl;

	cout << "删除后的数组 ：" << endl;
	output(a, m);
	return 0;
}