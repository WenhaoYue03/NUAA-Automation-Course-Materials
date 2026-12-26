#include<iostream>
#include<fstream> 
#include<cstring>
#include<cmath>
using namespace std;

class City
{
	private:
		int number;						//城市编号
		char name[20];					//城市名称 
		int x,y;						//城市坐标
		int *distance;					//动态数组，存储当前城市与其他城市的距离，根据城市坐标自动计算 
	public:
		City(int num=0,char *na=NULL,int xpos=0,int ypos=0)	//构造函数
		{
			number = num;
			if(na)
				strcpy(name,na);
			else
				strcpy(name,"");
			x = xpos;
			y = ypos;
			distance = NULL;
		}
		~City()							//析构函数 
		{
			if(distance)
				delete [] distance;
		}
		void setNumber(int num)				//设置城市编号 
		{
			number=num;
		} 
		void setName(char *na)				//设置城市名称
		{
			if(na)
				strcpy(name,na);
			else
				strcpy(name,"");
		} 
		void setPosition(int xpos,int ypos)	//设置城市坐标 
		{
			x = xpos;
			y = ypos;
		} 
		void setDistance(int *dist)			//通过指针形参，指向包含城市之间距离的数组空间
		{
			if(distance)
				delete [] distance;
			distance = dist;
		} 
		char *getName()						//读取城市名称
		{
			return name;
		} 
		int getNum()						//读取城市编号
		{
			return number;
		} 
		int getX()							//读取城市x坐标
		{
			return x;
		}
		int getY()							//读取城市y坐标 
		{
			return y;
		}
		void show()							//显示城市数据 
		{
			cout<<"城市编号："<<number<<'\t'<<"城市名称："<<name<<'\t'<<"城市坐标：（"<<x<<','<<y<<"）\n"; 
		} 
};

class Map
{
	private:
		City *cities;					//城市信息数组 
		int curCounter;					//当前城市数量 
		int maxCounter;					//最大城市数量
	public:
		Map(int maxc=10)	//构造函数 
		{
			if(maxc)
				cities = new City[maxc];
			curCounter=0;
			maxCounter=maxc;	
		}
		Map(Map &m)						//拷贝构造函数
		{
			if(m.maxCounter)
			{
				cities = new City[m.maxCounter];
				for(int i=0;i<m.curCounter;i++)
					cities[i] = m.cities[i];
			}
			else
				cities = NULL;
			curCounter = m.curCounter ;
			maxCounter = m.maxCounter;
		} 
		~Map()							//析构函数 
		{
			if(cities)
				delete [] cities; 
		} 
		double Distance(int x1,int y1,int x2,int y2)	//计算两个坐标点之间的距离 
		{
			return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
		}
		void CalcDistance()				//根据各个城市的坐标，计算城市之间的距离
		{
			for(int i=0;i<curCounter;i++)
			{
				int *p;
				p=new int [curCounter];
				for(int j=0;j<curCounter;j++)
					p[j]=Distance(cities[i].getX(),cities[i].getY(),cities[j].getX(),cities[j].getY()) ;
				cities[i].setDistance(p);	
			}
		} 
		void AddCity(int num,char *na,int x,int y);		//增加一个城市信息，输入新城市坐标、城市编号和城市名称 
		void DeleteCity(int num);		//根据城市编号删除城市信息
		void SaveCity()					//保存城市信息进入map.txt文件
		{
			ofstream out("map.txt");
			
			out<<curCounter<<endl;
			for(int i=0;i<curCounter;i++)
				out<<cities[i].getNum()<<'\t'<<cities[i].getName()<<'\t'<<cities[i].getX()<<'\t'<<cities[i].getY()<<endl;
				
			out.close();
		} 
		void ReadCity() 				//读取map.txt文件中的城市信息 
		{
			ifstream in("map.txt");
			char name[20];
			int num,x,y,counter;
			
			in>>counter;
			for(int i=0;i<counter;i++)
			{
				in>>num>>name>>x>>y;
				AddCity(num,name,x,y);
			}				
				
			in.close();
		}
		void UpdateCity(int num)		//根据城市编号修改城市信息
		{
			int r=FindCity(num),n,x,y;
			char na[20];
			
			if(r==-1)
				return;
			else
				{
					cout<<"请输入新城市编号：";
					cin>>n;
					cities[r].setNumber(n);
					
					cout<<"请输入新城市名称：";
					cin>>na;
					cities[r].setName(na); 
					
					cout<<"请输入新城市坐标(x,y)：";
					cin>>x>>y;
					cities[r].setPosition(x,y);
				}
			CalcDistance();
		}
		int FindCity(int num)			//根据城市编号查询城市信息
		{
			for(int i=0;i<curCounter;i++)
				if(cities[i].getNum()==num)
					return i;
			cout<<num<<"城市编号不存在！"<<endl;
			return -1;	
		}
		void ShowCities()				//显示全部城市信息 
		{
			if(curCounter>0)
				for(int i=0;i<curCounter;i++)
					cities[i].show() ; 
			else
				cout<<"当前没有城市信息。\n"; 
		} 	 
		int GetCurCounter()				//读取当前城市数量 
		{
			return curCounter;
		}
		int GetPostionX(int num)		//根据城市编号读取城市坐标x
		{
			return cities[num].getX();
		} 
		int GetPostionY(int num)		//根据城市编号读取城市坐标y
		{
			return cities[num].getY();
		} 
		void ShowCity(int num)			//根据城市编号显示对应的城市信息
		{
			cities[num].show() ;
		} 
}; 

void Map::AddCity(int num,char *na,int x,int y)			//增加一个城市信息，输入新城市坐标和有连接的城市编号
{
		
	if(curCounter==maxCounter)
	{
		City *newp;
		newp = new City[maxCounter+10];
		
		for(int i=0;i<curCounter;i++)
			newp[i] = cities[i];
			
		delete [] cities;
		maxCounter += 10;
		cities = newp;
	}
	
	cities[curCounter].setNumber(num);
	cities[curCounter].setName(na);
	cities[curCounter].setPosition(x,y);
	
	curCounter++;
}

void Map::DeleteCity(int num)		//根据城市编号删除城市信息
{
	int i=FindCity(num);
	
	if(i!=-1)
		for(int j=i;j<curCounter-1;j++)
			cities[j]=cities[j+1];
	
	curCounter--;
}

class Plane
{
	private:
		int number;						//飞机编号 
		char name[20];					//飞机型号名称 
		double weight;					//飞机重量，吨 
		int x,y;						//飞机坐标 
	public:
		Plane(int num=0,char *na=NULL,double w=0,int xpos=0,int ypos=0 )		//构造函数 
		{
			number=num;
			if(na)
				strcpy(name,na);
			else
				strcpy(name,"");
			weight = w;
			x = xpos;
			y = ypos;
		} 
		void show()		
		{
			if(number>0)
			{
				cout<<"飞机编号："<<number<<'\t'<<"飞机名称："<<name<<'\t'<<"飞机重量："<<weight<<'\t'; 
				cout<<"飞机坐标：（"<<x<<','<<y<<"）\n";	
			}
			else
				cout<<"没有飞机信息！\n"; 
			 
		}
		int CanBrake(double sp,double reDistance) 		//判断当前是否可以刹车，判断公式为：重量(吨)*速度(公里/小时)/5 < 跑道剩余距离(米) 
		{
			if(number!=0)
				if(weight*sp/5 < reDistance)
					return 1;
				else
					return 0;
			else
				return -1;		
		} 
		void RadarFind(double radarRadius,Map m)   	//根据当前坐标和雷达半径，扫描地图信息，将半径内的城市显示出来
		{
			int c=m.GetCurCounter();
			
			if(number!=0)
				for(int i=0;i<c;i++)
					if(m.Distance(x,y,m.GetPostionX(i),m.GetPostionY(i)) <= radarRadius)
						m.ShowCity(i);
			else
				cout<<"没有设置飞机信息";			
		}
		void SetPlane(int num,char *na,double w,int xpos,int ypos)		//设置一个飞机信息
		{
			number=num;
			if(na)
				strcpy(name,na);
			else
				strcpy(name,"");
			weight = w;
			x = xpos;
			y = ypos;
		}
}; 



int menu_select()
{
	char *m[13]={"1. 增加城市信息",  		//菜单项的指针数组
	             "2. 删除城市信息",
	             "3. 修改城市信息",
	             "4. 保存城市信息至文件",
	             "5. 从文件读取城市信息",
	             "6. 显示所有城市信息",
	             "7. 设置飞机信息",
	             "8. 显示飞机信息",
	             "9. 判断起飞飞机是否可以刹车",
	             "10. 查询飞机雷达半径内所有城市信息",
	             "0. 退出" };
	int i, choice; 
	do {
		system("cls");  //清屏
		for(i=0; m[i]; i++)
			cout<<m[i]<<endl;
		cout<<"Input 1-10,0: ";
		cin>>choice;
	} while(choice<0 || choice>10);
	return(choice);
} 

int main()
{
	Map m;
	Plane n; 
	
	char name[20];
	int num,x,y;
	double w,sp,re;
	
	m.ReadCity(); 
	
	for( ; ; )
	{
		switch(menu_select( )) 
		{
			case 1:
				cout<<"请输入新城市编号：";
				cin>>num;
		
				cout<<"请输入新城市名称：";
				cin>>name;
	
				cout<<"请输入新城市坐标（x，y）：";
				cin>>x>>y;
				m.AddCity(num,name,x,y);
				
				system("pause");
				break;
			case 2:
				cout<<"请输入想删除的城市编号：";
				cin>>num;
				m.DeleteCity(num); 
				
				system("pause");
				break;
			case 3:
				cout<<"请输入想修改的城市编号：";
				cin>>num;
				m.UpdateCity(num); 
				
				system("pause");
				break;
			case 4:
				m.SaveCity(); 
				
				system("pause");
				break;
			case 5:
				m.ReadCity(); 
				
				system("pause");
				break;
			case 6:
				m.ShowCities(); 
				
				system("pause");
				break;
			case 7:
				cout<<"请输入新飞机编号：";
				cin>>num;
		
				cout<<"请输入新飞机名称：";
				cin>>name;
	
				cout<<"请输入新飞机重量（吨）：";
				cin>>w;
				
				cout<<"请输入新飞机坐标（x，y）：";
				cin>>x>>y;
				
				n.SetPlane(num,name,w,x,y);
				
				system("pause");
				break;
			case 8:
				n.show(); 
				
				system("pause");
				break;
			case 9:
				cout<<"请输入当前飞机速度（公里/小时）：";
				cin>>sp;
				cout<<"请输入跑道剩余距离（米）：";
				cin>>re; 
				if(n.CanBrake(sp,re)==0)
					cout<<"不可以刹车！！！"<<endl;
				else if(n.CanBrake(sp,re)==-1) 
					cout<<"没有飞机信息！！！"<<endl;
				else
					cout<<"可以刹车！！！"<<endl; 
				
				system("pause");
				break;
			case 10:
				cout<<"请输入当前雷达半径（公里）：";
				cin>>re;
				n.RadarFind(re,m); 
				
				system("pause");
				break;
			case 0:
				cout<<"Goodbye!"<<endl; 
				system("pause");
				return 0; 
		}
	}
	return 0;
}



