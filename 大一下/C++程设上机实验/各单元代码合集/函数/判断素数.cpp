#include<iostream>
using namespace std;
bool isprime(int x)
{
	int k, i;
	k=sqrt(x);
	for (i = 2; i <= k; i++)
	{
		if (x % i == 0)
			return false;
	}
	return true;
}
int main()
{
	int i,k = 0;
	for (i = 100; i <= 200; i++)
	{
		isprime(i);
		if (isprime(i) == 1)
		{
			cout << i << '\t';
				k++;
				if (k % 8 == 0)
					cout << endl;
		}
	}
	return 0;
}