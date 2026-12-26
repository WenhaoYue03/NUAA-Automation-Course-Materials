#include<iostream>
#include<fstream>
#include<cmath>
#include<iomanip>
using namespace std;
int main()
{
	double x;
	
	ofstream out("table.txt");
	out << "Number" << setw(10) << "Square" << setw(20) << "Square root" << endl;
	out.setf(ios::fixed);
	for (x = 1.0; x <= 100; x++)
	{
		out << x << setw(10) << x * x ;
		out << setw(20)<< setprecision(4)<< sqrt(x) << endl;
	}
	out.close();
	return 0;
}