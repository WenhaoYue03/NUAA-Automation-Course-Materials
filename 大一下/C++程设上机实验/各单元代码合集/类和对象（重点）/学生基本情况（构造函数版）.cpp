#include<iostream>
using namespace std;
class Student
{
private:
	char Name[50];
	char* Num;
	int math, english, phy, cpp;
	
public:
	Student(char* Name = NULL, char* Num = NULL, int math = 0, int english = 0, int phy = 0, int c=0);
	Student(Student&s);
	~Student();
	void setNameNo(char* name, char* no);
	void setScores(int m, int e, int p, int c);
	int total();
	int average();
	void outputInfo();
	
};
Student::Student(char* Name , char* Num , int math , int english , int phy, int c)
{
	if (Name)
		strcpy(this->Name, Name);
	else strcpy(this->Name, "/0");
	if (Num)
	{
		this->Num = new char[strlen(Num) + 1];
		strcpy(this->Num, Num);
	}
	else this->Num = NULL;
	this->math = math;
	this->english = english;
	this->phy = phy;
	this->cpp = c;
}
Student::Student(Student&s)
{
	if (s.Name)
		strcpy(Name, s.Name);
	else strcpy(Name, "/0");
	if (s.Num)
	{
		Num = new char[strlen(s.Num) + 1];
		strcpy(Num, s.Num);
	}
	else  strcpy(Num, "/0");
	math = s.math;
	english = s.english;
	phy = s.phy;
	cpp = s.cpp;
}
void Student::setNameNo(char* name, char* no)
{
	strcpy(Name, name);
	if (no)
	{
		Num = new char[strlen(no) + 1];
		strcpy(Num, no);
	}
	else Num = NULL;

}
void Student::setScores(int m, int e, int p, int c)
{
	math = m;
	english = e;
	phy = p;
	cpp = c;

}
int Student::total()
{
	int sum;
	sum = math + english + phy + cpp;
	return sum;
}
int Student::average()
{
	int t, a;
	t = total();
	a = t / 4;
	return a;

}
void Student::outputInfo()
{
	cout << "学生姓名:" << Name << endl;
	cout << "学号:" << Num << endl;
	cout << "数学成绩：" << math << endl << "物理成绩：" << phy << endl << "英语成绩：" << english << endl << "C++成绩：" << cpp << endl;
	int a;
	a = average();
	cout << "平均成绩为：" << a << endl;

}
Student::~Student()
{
	delete[]Num;
}
int main()
{
	Student stu1;
	stu1.setNameNo("张三", "114514");
	stu1.setScores(100, 99, 60, 99);
	stu1.outputInfo();
	Student stu2("李四","1919810", 100, 90, 90, 100);
	stu2.outputInfo();
	return 0;
}