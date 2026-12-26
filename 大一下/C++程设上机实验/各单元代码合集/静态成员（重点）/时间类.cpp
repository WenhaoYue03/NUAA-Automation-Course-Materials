#include<iostream>
using namespace std;
class Time
{private:
	int hour;
	int minute;
	int second;
	static int baseh, basem, bases;
	static int timetosecond(Time t) 
	{
		return t.hour * 3600 + t.minute * 60 + t.second;
	}
public:
	Time(int hour = 0, int minute = 0, int second = 0) :hour(hour), minute(minute), second(second){}
	static int timebasediffence(Time t)
	{
		return (t.hour - baseh) * 3600 + (t.minute - basem) * 60 + (t.second - bases);
	}
	void show()
	{
		cout << hour << ":" << minute << ":" << second << endl;
	}
	friend int diffence(Time t1, Time t2);
	
};
int Time::baseh = 1, Time::basem = 10, Time::bases = 10;
int diffence(Time t1, Time t2)
{
	return t1.timetosecond(t1) - t2.timetosecond(t2);
}
int main()
{
	
	Time t1(1, 11, 02);
	Time t2(1, 12, 50);
	t1.show(); t2.show();
	cout<<"t1与基准时间差"<<Time::timebasediffence(t1) << endl;
	cout<< "t2与基准时间差" << Time::timebasediffence(t2)<<endl;
	cout << "t1,t2时间差是：" << diffence(t1, t2) << endl;
	return 0;

	
}
