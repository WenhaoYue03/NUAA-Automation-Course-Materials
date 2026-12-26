#include<iostream>
using namespace std;
class Student
{
public:
	char Name[50];
	char *Num;
	int math,english,phy,cpp;
	
	void setNameNo(char* name, char* no);
	void setScores(int m, int e, int p, int c);
	int total();
	int average();
	void outputInfo();
	~Student();
};
void Student::setNameNo(char* name, char* no)
{
	strcpy(Name, name);
	if (no)
	{
		Num = new char[strlen(no)+1];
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
	int t,a;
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
	return 0;
}