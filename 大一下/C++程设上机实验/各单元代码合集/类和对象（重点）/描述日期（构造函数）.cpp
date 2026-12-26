#include<iostream>
using namespace std;
class Date
{
	int year, month, day;

public:
	Date()
	{
		year = 2024;
		month = 5;
		day = 28;
	}
	Date(int a)
	{
		year = a;
		month = 5;
		day = 28;
	}
	Date(int a, int b)
	{
		year = a;
		month = b;
		day = 28;
	}
	Date(int a, int b, int c)
	{
		year = a;
		month = b;
		day = c;
	}
	Date(Date& d)
	{
		year = d.year;
		month = d.month;
		day = d.day;
	}
	void setymd(int a, int b, int c);
	void getymd(int* a, int* b, int* c);
	void getymd(int& a, int& b, int& c);
	bool leapyear();
	void increaseday();
	void show();
	
};
void Date::setymd(int a, int b, int c)
{
	year = a;
	month = b;
	day = c;
}
void Date::getymd(int* a, int* b, int* c)
{
	*a = year;
	*b = month;
	*c = day;
}
void Date::getymd(int& a, int& b, int& c)
{
	a = year;
	b = month;
	c = day;
}
bool Date::leapyear()
{
	if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
		return true;
	else return false;
}
void Date::increaseday()
{
	day++;
	if ((month == 4 || month == 6 || month == 9 || month == 11) && day == 32)
	{
		day = day - 30;
		month++;
	}
	else if (month == 2 && (leapyear() == 1) && day == 30)
	{
		day = day - 29;
		month++;
	}
	else if (month == 2 && (leapyear() == 0) && day == 29)
	{
		day = day - 28;
		month++;
	}
	else if (day == 32)
	{
		day = day - 31;
		month++;
	}
}
void Date::show()
{
	cout << year << "/" << month << "/" << day << endl;
}
int main()
{
	int a, b, c;
	cout << "ÇëÊäÈëÈÕÆÚ" << endl;
	cin >> a >> b >> c;
	
	Date d1, d2(a), d3(a, b), d4(a, b, c), d5(d4);
	d1.show();
	d2.show();
	d3.show();
	d4.show();
	d5.show();
	return 0;

}