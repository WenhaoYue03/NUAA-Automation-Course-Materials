#include<iostream>
using namespace std;
void itoa(int n, char* s)
{
	int i, j;
	char c;
	for (i = 0; n; i++)
	{
		s[i] = n % 10 + '/0';
		n = n / 10;
	}
	s[i] = '\0';
	for (j = i - 1, i = 0; i < j; i++, j--)
	{
		c = s[i];
		s[i] = s[j];
		s[j] = c;
	}
}
class Date
{
private:
	int year, month, day;
public:
	Date(int y=0, int m=0, int d=0)
	{
		year = y;
		month = m;
		day = d;
	}
	void setdate(int y, int m, int d)
	{
		year = y;
		month = m;
		day = d;
	}
	void getdate(char*ymd)
	{
		char n1[50], n2[50], n3[50];
		itoa(year,n1);
		itoa(month, n2);
		itoa(day, n3);
		strcat(ymd, n1);
		strcat(ymd, "/");
		strcat(ymd, n2);
		strcat(ymd, "/");
		strcat(ymd, n3);
	}
};
class Time
{
private:
	int hour, minute, second;
public:
	Time(int h=0, int min=0, int s=0)
	{
		hour = h;
		minute = min;
		second = s;
	}
	void settime(int h, int min, int s)
	{
		hour = h;
		minute = min;
		second = s;
	}
	void gettime(char* hms)
	{
		char h[3], min[3], s[3];
		itoa(hour, h);
		itoa(minute, min);
		itoa(second, s);
		strcat(hms, h);
		strcat(hms, ":");
		strcat(hms, min);
		strcat(hms, ":");
		strcat(hms, s);
	}
};
class DateTime:public Date,public Time
{
public:
	DateTime(int y = 0, int m = 0, int d = 0, int h = 0, int min = 0, int s = 0):Date(y,m,d),Time(h,min,s){}
	void setDateTime(int y, int m, int d, int h, int min, int s)
	{
		Date::setdate(y, m, d);
		Time::settime(h, min, s);
	}
	void getDateTime(char* dt)
	{
		char rq[11] = "\0";
		char sj[9] = "\0";
		getdate(rq);
		gettime(sj);
		strcat(dt, rq);
		strcat(dt, "  ");
		strcat(dt, sj);
	}

};
int main()
{
	char ymd[11] = "\0";
	Date date(2015, 1, 30);
	date.getdate(ymd);
	char hmd[9] = "\0";
	Time time(12, 30, 12);
	time.gettime(hmd);
	char ymd_hmd[23] = "\0";
	DateTime datetime(2015, 1, 30, 12, 30, 12);
	datetime.getDateTime(ymd_hmd);
	cout << ymd_hmd << endl;
}