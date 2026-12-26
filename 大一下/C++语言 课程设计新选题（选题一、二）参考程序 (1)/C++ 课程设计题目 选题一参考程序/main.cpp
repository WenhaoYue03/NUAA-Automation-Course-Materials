#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <conio.h>
using namespace std;

struct Timetable		//车辆车次信息结构体
{
	char no[10];//班次
	int hour;//发车时间（时）
	int minute;//发车时间（分）
	char Starting_station[10];//始发站
	char Last_station[10];//终点站
	float time;//行车时间
	int fare;
	int max_number;//最大载客数
	int sold_number;//已售票数
}; 

void GetPwd(char *pwd);
void Signin();
int AddBus(Timetable *timetables,int n);
int find(Timetable *timetables,int n,char *no);
int find(Timetable *timetables,int n,char *Last_station,int *b);
int DelBus(Timetable *timetables,int n);
int AdminWindowSelect();
int MainWindowSelect();
int PassagerWindowSelect();
void TicketDelete(Timetable *timetables,int n);
void TicketOrder(Timetable *timetables,int n);
int StopSerive(Timetable *timetables,int n,char *no);
void ShowTimetable(Timetable *timetables,int n);
void ShowTitle();
void ShowBusInfo(Timetable *timetables,int n, int idx);
int ReadFromFile(Timetable *timetables,int n,char *filename);
void int2str(int n,char *str);
void GenerateLogFileName(char *filename);
int WritetoFile(Timetable *timetables,int n,char *filename);
int QueryWindowSelect();
void Query(Timetable *timetables,int n);
void AdminMode(Timetable *timetables,char *filename);
void SortbyTime(Timetable *timetables,int n);
void PassagerMode(Timetable *timetables,char *filename);


void GetPwd(char *pwd)  //将输入的字符串中的字符转换为*
{	cin.sync();//清空cin数据流里的内容
	int i=0;
	char ch;	
	while(1)
	{	ch= getch();//在头文件conio.h中，从键盘上读取一个字符
		if (ch=='\r')  //如果输入的是回车符号
			break;
		else 
			if (ch=='\b')  //如果输入的是退格符号
			{	cout<<"\b \b";
				i--;
			}
			else
			{	pwd[i++]=ch;	
				cout<<'*';	
			}
	}
	pwd[i]='\0';
	cout<<'\n';	
}

void Signin()      //登录
{	char pwd[20];    
	char ID[20];
	cout<<"请输入你的用户名："; //输入提示
	cin.sync();
	cin>>ID;
	cout<<"请输入密码：";//输入提示
	GetPwd(pwd);//输入密码并转换成*号
	
	while (strcmp(ID,"admin")!=0 || strcmp(pwd,"123")!=0)  //设定用户为admin，密码为123
	{		
		cout<<"你输入的用户或密码错误，请重新输入用户和密码：\n";
		cout<<"请输入你的用户名：";
		cin>>ID;
		cout<<"请输入密码：";
		GetPwd(pwd);			
	};
	cout<<"登录成功！！\n"; system("pause");
	return ;
}

int AddBus(Timetable *timetables,int n)     //需要将更改的信息添加到文件中     
{	int i,j=5;
	char num[10];
	system("cls");             //清屏	

	cout<<"请输入要增加的班次号:\n";
	cin>>num;
	
	while ((i=find(timetables,n,num))!=-1)
	{	cout<<"该班车号已经存在，请重新输入";
		cin>>num;
		i=find(timetables,n,num);
	};
	int hour,minute,max,fare;
	float time;
	char start[10],last[10];
	cout<<"请输入该班次的时间，始发站，终点站，大约时长，票价，最大载客人数:\n";
	cin>>hour>>minute>>start>>last>>time>>fare>>max;
	timetables[n].hour = hour;
	timetables[n].minute = minute;
	timetables[n].max_number = max;
	timetables[n].time = time;
	timetables[n].fare = fare;
	strcpy(timetables[n].no,num);
	strcpy(timetables[n].Starting_station,start);
	strcpy(timetables[n].Last_station ,last);	
	timetables[n].sold_number = 0;
	cout<<"添加成功\n"; n++;
	WritetoFile(timetables,n,"bus.txt");
	return n;
}
     
int find(Timetable *timetables,int n,char *no)				//按班次查找
{
	int i;
	for(i=0;i<n;i++)
	{
		if(strcmp(no,timetables[i].no)==0)       //判断字符串比较是否相等，如果符合则输出车次等信息      
		{	return i;
			break;
		}
	}	
	return -1;
}

int find(Timetable *timetables,int n,char *Last_station,int *b)      //按终点站查找  
{
	int i,j=0;
	for(i=0;i<n;i++)
	{
		if(strcmp(timetables[i].Last_station,Last_station)==0)       //判断字符串比较是否相等，如果符合则输出车次等信息      
			b[j++]=i;
	}	
	if (j>0)
		return j;
	return -1;
}

int DelBus(Timetable *timetables,int n)              //删除班次信息,需要将更改的信息添加到文件中
{	int i,h=0;
	char num[10];
	char r;
	cout<<"请输入要删除的班次:\n";
	cin>>num;
	i=find(timetables,n,num);        //调用班次查询函数
	if(i==-1)      //全部匹配后但无匹配项
	{	
		cout<<"输入错误,无此班次!\n";
		cin.get();    //收集回车
		AdminWindowSelect();
		return n;
	}
	else
	{
		ShowTitle();
		ShowBusInfo(timetables,n,i);
		cout<<"确定?(y/n)\n";
		cin>>r;getchar();
		if(r=='y'||r=='Y')
		{	
			for(;i<n-1;i++)            
				timetables[i]=timetables[i+1];
			n--;      //班次总数减1
			WritetoFile(timetables,n,"bus.txt");
			cout<<"删除成功\n";
		}		
		return n;		
	}
}

int AdminWindowSelect() 				//管理员菜单界面
{
	system("cls");
	int num;
	cout<<"\n\t********************管理员菜单***********************\n";
	cout<<"\t\t\t\t1、增加车次信息\n\t\t\t\t2、时刻表浏览\n\t\t\t\t3、车辆信息查询\n\t\t\t\t4、注销车次\n\t\t\t\t5、返回\n";
	cout<<"\t\t\t      请输入需要运行的命令编号\n";
	cout<<"\t************************************************************\n";	
	cin.sync();
	cin>>num;
	while(num<=0 || num>6)
	{	cout<<"非法输入,请输入需要运行的命令编号\n";
		cin>>num;
	};
	return num;
}

int MainWindowSelect()  //访问身份选择菜单
{
	int num;
	system("cls");
	cout<<"\n\t*******************欢迎使用车票管理系统*********************\n";
	cout<<"\t\t\t\t请选择您的登录方式：\n";
	cout<<"\t\t\t\t1.管理员登录\n";
	cout<<"\t\t\t\t2.普通登录\n";
	cout<<"\t\t\t\t3.退出\n";
	cout<<"\t************************************************************\n";
	cin>>num;	
	while(num<=0 || num>3)
	{
		cout<<"非法输入,请输入需要运行的命令编号\n";
		cin>>num;
	}
	return num;
}

int PassagerWindowSelect()				//普通用户登录菜单
{
	system("cls");
	cout<<"\n\t****************顾客登录菜单**********************\n";
	cout<<"\t\t\t\t1、车辆信息查询\n\t\t\t\t2、购买车票\n\t\t\t\t3、退回车票\n\t\t\t\t4、返回\n";
	cout<<"\t\t\t      请输入需要运行的命令编号\n";
	cout<<"\t************************************************************\n";
	int num;
	cin>>num;
	while(num>4 || num<1)
	 {	cout<<"非法输入，请输入需要运行的命令编号:\n";
		cin>>num;	
	}
	return num;
}

void TicketDelete(Timetable *timetables,int n)          //退票函数
{	
	int idx;
	char num[10];
	system("cls");             //清屏
	cout<<"请输入要退票的班次(若要返回上一层界面请输入0):\n"; cin>>num;
	if (strcmp(num,"0")==0)
		return;

	if((idx = find(timetables,n,num))==-1)
	{cout<<"没有该车次"; return;}
	
	system("cls");             //清屏
	ShowTitle();
	ShowBusInfo(timetables,n, idx);
	if(StopSerive(timetables,n,timetables[idx].no)==0)   //判断是否停止售票
	{	
		cout<<"请输入退票数：";
		int tickets;		cin>>tickets;
		if (tickets<=timetables[idx].sold_number && tickets>0)
		{	timetables[idx].sold_number-=tickets;                //使已售的票数更新
			cout<<"班次为"<<timetables[idx].no<<"的票退票成功!\n";
			cin.sync();       
			return;	
		}	
		else {cout<<"退票数大于已售票数，请重新确认退票数\n";return;}
	}
	else
	{
		cout<<"该班车已停止退票,无法退票!\n";
		cin.sync();
		return;
	}	
}

void TicketOrder(Timetable *timetables,int n)  //售票函数         
{		
	int idx;
	char num[10];
	system("cls");             //清屏
	cin.sync();
	cout<<"请输入要订票的班次(若要返回上一层界面请输入0):\n";cin>>num;	
	if (strcmp(num,"0")==0)
	{	return ;}

	if ((idx = find(timetables,n,num))!=-1)
		{
			ShowTitle();
			ShowBusInfo(timetables,n, idx);
			if(timetables[idx].sold_number<timetables[idx].max_number && StopSerive(timetables,n,timetables[idx].no)==0)    //判断是否有票且未到停止售票
			{	
				cout<<"请输入购买票数：";
				int tickets;		cin>>tickets;
				if (tickets<=timetables[idx].max_number-timetables[idx].sold_number)
				{	timetables[idx].sold_number+=tickets;                //使已售的票数更新
					cout<<"班次为"<<timetables[idx].no<<"的票订票成功!\n";
					cin.sync();       					
				}
				else cout<<"剩余车票数不足\n";
			}
			else
			{	
				cout<<"该班次已满或已停止售票!\n";system("pause");
				cin.sync();				
			}
		}
	else 
	{	cout<<"没有该车次\n";system("pause");
		return;
	}
}

int StopSerive(Timetable *timetables,int n,char *no)         //判断是否停止售票或退票，0:可以，1：不可以
{
	struct tm *local;       //时间结构体 
	time_t t;				//把当前时间给t
	t=time(NULL);             
	local = localtime(&t);      //获取当前系统时间 
	int i = find(timetables,n,no);

	if ((local->tm_hour*60 + local->tm_min) + 10 < (timetables[i].hour*60+timetables[i].minute))	      
		return 0;      
	return 1;
}

void ShowTimetable(Timetable *timetables,int n)             //显示车次函数
{
	int i;
	system("cls");                 //清屏
	ShowTitle();
	for(i=0;i<n;i++)    //按班次顺序输出       
		ShowBusInfo(timetables,n,i);			
}

void ShowTitle()
{
	system("cls"); 
	cout<<"**************************车次信息**********************************\n";	
	cout<<"\n班次\t时间\t起点\t终点\t时长\t票价\t额定量\t已售票\t是否发车\n";
}

void ShowBusInfo(Timetable *timetables,int n, int idx)   //显示第idx量班次信息   
{	
	struct Timetable tmp = timetables[idx];	
	cout<<tmp.no<<'\t'<<tmp.hour<<":"<<tmp.minute<<"\t"<<tmp.Starting_station<<'\t'<<tmp.Last_station<<"\t"<<tmp.time<<"\t"<<tmp.fare <<"\t"<<tmp.max_number<<"\t"<<tmp.sold_number;
	StopSerive(timetables,n,timetables[idx].no)?cout<<"\t已发车\n":cout<<"\t未发车\n";
}

int ReadFromFile(Timetable *timetables,int n,char *filename)
{
	ifstream infile;
	int i =0;
	infile.open(filename);
	if (!infile)
		return -1;

	Timetable Tmp;
	while(infile.peek()!=EOF) 
	{
		infile>>Tmp.no;
		infile>>Tmp.hour;
		infile>>Tmp.minute;
		infile>>Tmp.Starting_station;
		infile>>Tmp.Last_station;
		infile>>Tmp.time;
		infile>>Tmp.fare;
		infile>>Tmp.max_number;
		infile>>Tmp.sold_number;
		timetables[i++] = Tmp;
	};
	infile.close();
	return i;
}

void int2str(int n,char *str) //将数字转换成字符串
{
	int i=0,j;
	while(n!=0)
	{
		str[i++] = n%10+'0';
		n=n/10;
	}
	str[i] = '\0';
	for (j=0,i=i-1;j<i;j++,i--)
	{
		char t = str[i];
		str[i] = str[j];
		str[j] = t;
	}	
}

void GenerateLogFileName(char *filename)
{
	filename[0] = '\0';
	struct tm *local;				//时间结构体 
	time_t t;  //把当前时间给t
	t=time(NULL);					//NULL在stdio.h中定义为0
	local = localtime(&t);			//获取当前系统时间 
	
	char year[5],month[3],day[3];	//将年月日分别转换成字符串型
	int2str(1900+local->tm_year,year);
	int2str(1+local->tm_mon,month);
	int2str(local->tm_mday,day);

	strcat(filename,year);					//生成日志文件名
	strcat(filename,"-");
	strcat(filename,month);
	strcat(filename,"-");
	strcat(filename,day);
	strcat(filename,".log");
	return ;
}

int WritetoFile(Timetable *timetables,int n,char *filename)
{
	ofstream outfile;
	int i =0;
	outfile.open(filename);
	if (!outfile)
	{
		cout<<"文件"<<filename<<"打开错误!\n";
		cin.get();
		return -1;
	}
	Timetable Tmp ;
	for (int i = 0;i<n;i++)
	{
		Tmp = timetables[i];
		if (i!=n-1)
			outfile<<Tmp.no<<'\t'<<Tmp.hour<<'\t'<<Tmp.minute<<'\t'<<Tmp.Starting_station<<'\t'<<Tmp.Last_station<<'\t'<<Tmp.time<<'\t'<<Tmp.fare<<'\t'<<Tmp.max_number<<'\t'<<Tmp.sold_number<<'\n';
		else
			outfile<<Tmp.no<<'\t'<<Tmp.hour<<'\t'<<Tmp.minute<<'\t'<<Tmp.Starting_station<<'\t'<<Tmp.Last_station<<'\t'<<Tmp.time<<'\t'<<Tmp.fare<<'\t'<<Tmp.max_number<<'\t'<<Tmp.sold_number;
	}
	outfile.close();
	return 0;
}

int QueryWindowSelect()
{
	system("cls");
	cout<<"\n\t****************车辆信息查询菜单**********************\n";
	cout<<"\t\t\t\t1、按班次号码查询\n\t\t\t\t2、按终点站查询\n\t\t\t\t3、退出查询\n";
	cout<<"\t\t\t      请输入需要运行的命令编号\n";
	cout<<"\t************************************************************\n";
	int num;
	cin>>num;
	while(num>3 || num<1)
	 {	cout<<"非法输入，请输入需要运行的命令编号:\n";
		cin>>num;	
	}
	return num;
}

void Query(Timetable *timetables,int n)  
{
	int QueryChoice;
	cout<<"请输入你的选择：1.按车次查询；2.按终点站查询；3.退出\n";
	cin>>QueryChoice;
	if (QueryChoice ==1)
	{	char num[10];
		cout<<"请输入要查询的班次：\n";  cin>>num;
		int idx;
		if((idx=find(timetables,n,num))!=-1)
			ShowTitle(),ShowBusInfo(timetables,n,idx);
		else cout<<"没有该车次\n";
	}

	if (QueryChoice ==2)
	{	char dest[10];
		int idx[20],m;
		cin.sync();
		cout<<"请输入要查询的终点站名：\n"; cin>>dest;			
		if((m=find(timetables,n,dest,idx))!=-1)
		{
			Timetable Tmp[20];
			for (int i = 0;i<m;i++)
				Tmp[i] = timetables[idx[i]];
			SortbyTime(Tmp,m);
			ShowTitle();	
			for (int k = 0;k<m;k++)
				ShowBusInfo(Tmp,n,k);

		}
	else cout<<"没有到达该终点站的车次\n",system("pause");
	}
	if(QueryChoice==3) //退出查询窗口
		return;
	
}

int InitializaionPassageMode(Timetable *timetables,char *LogFileName,char *filename)

{
	int n;
	
	if( (n=ReadFromFile(timetables,0,LogFileName))==-1) 
	{	n=ReadFromFile(timetables,0,filename);
		if (n!=-1)
		{	for (int i =0;i<n;i++)
				timetables[i].sold_number=0;
			if(WritetoFile(timetables,n,LogFileName)==-1)
			{	cout<<"文件"<<LogFileName<<"无法打开\n";
				return -1;
			}
		}
	}
	return n;
}

void AdminMode(Timetable *timetables,char *filename)  
{
	int n;
	Signin();
	n=ReadFromFile(timetables,0,"bus.txt");
	while(1)
	{	
		int AdminChoice = AdminWindowSelect();
		switch(AdminChoice)
		{
		case 1:	n = AddBus(timetables,n) ;WritetoFile(timetables,n,filename); system("pause");break;		//增加车次信息,并及时写到文件中
		case 2:	ShowTimetable(timetables, n);system("pause");break;	//浏览时刻表
		case 3:	Query(timetables,n);system("pause");break;	//车辆信息查询	   			
		case 4:	n = DelBus(timetables, n);system("pause");WritetoFile(timetables,n,filename); break;//注销车次,并及时写到文件中
		case 5: WritetoFile(timetables,n,filename); 	
			return ;//返回上级菜单,并将信息保存回bus.txt文件
		}		
	}
}

void SortbyTime(Timetable *timetables,int n)
{
	int i,j;
	for (i=0;i<n-1;i++)
		for (j=0;j<n-i;j++)
			if ((timetables[i].hour*60 + timetables[i].minute)>(timetables[i+1].hour*60 + timetables[i+1].minute))
			{
				Timetable Tmp = timetables[i];
				timetables[i]=timetables[i+1];
				timetables[i+1]=Tmp;
			}
}

void PassagerMode(Timetable *timetables,char *filename)
{
	char LogFileName[200];    //从日志文件中读取当天的信息，若该文件不存在，则从filename文件中读取,并将bus.txt的内容复制到日志文件中。
	int n;
	GenerateLogFileName(LogFileName);//根据当前日期生成日志名

	n = InitializaionPassageMode(timetables,LogFileName,filename);
	
	int PassagerChoice;
	while(1)
	{	switch(PassagerChoice= PassagerWindowSelect())
		{
		case 1:Query(timetables,n);system("pause");break;//车辆信息查询
		case 2:TicketOrder(timetables, n);WritetoFile(timetables,n,LogFileName); system("pause");break;//购买车票，并更改文件信息
		case 3:TicketDelete(timetables, n); WritetoFile(timetables,n,LogFileName); system("pause");break;//退回车票，并更改文件信息
		case 4:WritetoFile(timetables,n,LogFileName); system("pause");			
			return ;//返回上级菜单
		}
	}
} 

int Quit()
{
	cin.sync();
	cout<<"退出系统吗(y/n)?";	  
	char ans;
	cin>>ans;
	if (ans=='Y' || ans == 'y') 
		return 1;
	return 0;
}

int main()
{	int UserChoice;
	Timetable timetables[100];	
	while(1)
	{	switch(UserChoice = MainWindowSelect())
		{
		case 1:  AdminMode(timetables,"bus.txt");break;	 //管理员模式
		case 2:  PassagerMode(timetables,"bus.txt");break;	 //顾客模式	
		case 3:  if (Quit()!=1)continue;				 //退出
		}	
		if (UserChoice==3) break;
	}
	return 0;
}