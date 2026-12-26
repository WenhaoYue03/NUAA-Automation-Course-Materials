#include<iostream>
using namespace std;
class Line
{
public:
	int x1, x2, y1, y2;
	void setPoint1(int a, int b);
	
	void setPoint2(int c, int d);
	
	void getPoint1(int* p1, int* p2);
	void getPoint2(int& p1, int& p2);
	
	void outputtwopoint();
	
	double length();
	
};
void  Line::setPoint1(int a, int b)
{
	 x1 = a;
	 y1 = b;
}
void  Line::setPoint2(int c, int d)
{
	 x2 = c;
	 y2 = d;
}
void  Line::getPoint1(int* p1, int* p2)
{
	 *p1 = x1;
	 *p2 = x2;
}
void  Line::getPoint2(int& p1, int& p2)
{
	p1 = x2;
	p2 = y2;
}
void Line::outputtwopoint()
{
	cout << "x1=" << x1 << "y1=" << y1 << "x2=" << x2 << "y2=" << y2 << endl;
}
double  Line::length()
{
	double t;
	t = sqrt(1.0*(x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
	return t;
}
int main()
{
	int a, b, c, d;
	Line line;
	line.setPoint1(1, 1);
	line.setPoint2(2, 2);
	line.getPoint1(&a, &b);
	line.getPoint2(c, d);
	line.outputtwopoint();
	line.length();
	cout << line.length() << endl;
	return 0;

	
}