#include<iostream>
using namespace std;
#define PI  3.14
class point
{
protected:
	int x;
	int y;
public:
	point(int a = 0, int b = 0)
	{
		x = a;
		y = b;
	}
	point(point& p)
	{
		x = p.x;
		y = p.y;
	}
	void setpoint(int a, int b)
	{
		x = a;
		y = b;
	}
	void getpoint(int* p1, int* p2)
	{
		*p1 = x;
		*p2 = y;
	}
	void show()
	{
		cout << "横坐标：" << x << endl;
		cout << "纵坐标：" << y << endl;
	}
};
class circle :public point
{
protected:
	int radius;
public:
	circle(int a=0, int b=0, int c=0)
	{
		x = a; y = b;  radius = c;
	}
	circle(circle& c)
	{
		x = c.x;
		y = c.y;
	    radius = c.radius;
	}
	void setradius(int r)
	{
		radius = r;
	}
	void getradius(int& s)
	{
		s = radius;
	}
	double area()
	{
		return  PI * radius * radius;
	}
	void show()
	{
		cout << "圆心坐标:" << "(" << x << "," << y << ")" << endl;
		cout << "半径:" << radius << endl;
		cout << "圆的面积:" << area() << endl;
	}
};
class cylinder :public circle
{
protected:
	int height;
public:
	cylinder(int a = 0, int b = 0, int c = 0, int h = 0)
	{
		x = a; y = b;  radius = c; height = h;
	}
	cylinder(cylinder& c)
	{
		x = c.x;
		y = c.y;
		radius = c.radius;
		height = c.height;
	}
	void sethight(int h)
	{
		height = h;
	}
	void getheight(int* h)
	{
		*h = height;
	}
	double volume()
	{
		return area() * height;
	}
	void show()
	{
		cout << "圆心坐标：" << "(" << x << "," << y << ")" << endl;
		cout << "半径：" << radius << endl;
		cout << "高度：" << height << endl;
		cout << "体积：" << volume() << endl;
	}
	
};
int main()
{
	point p1(0, 0);
	circle c1(0, 0, 1);
	cylinder q1(0, 0, 1, 2);
	cylinder q2(0, 0, 1, 3);
	cylinder q3(q2);
	p1.show();
	c1.show();
	q1.show();
	q2.show();
	q3.show();


	return 0;
}