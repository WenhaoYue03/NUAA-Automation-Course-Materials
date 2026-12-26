#include<iostream>
#include<fstream>
using namespace std;
int main()
{
	ifstream in("scores.txt");
	ofstream out("results.txt");
    if (!in.is_open())
    {
        cout << "无法打开输入文件" << endl;
        return 1;
    }
    if (!out.is_open())
    {
        cout << "无法打开输出文件" << endl;
        return 1;
    }
	int a[100], i = 0;
	int s90 = 0, s80 = 0, s70 = 0, s60 = 0, s0 = 0;
	float n, sum = 0, max, min, average;
	while (in >> a[i])
	{
        i++;
	
	}
    n = i;
    max = min = a[0];
    for (i = 0; i < n; i++) {
        sum += a[i];
        if (a[i] > max) max = a[i];
        if (a[i] < min) min = a[i];

        if (a[i] >= 90) s90++;
        else if (a[i] >= 80) s80++;
        else if (a[i] >= 70) s70++;
        else if (a[i] >= 60) s60++;
        else s0++;
    }
    average = sum / n;


    out << "总人数: " << n << '\n';
    out << "最高分: " << max << '\n';
    out << "最低分: " << min << '\n';
    out << "平均分: " << average << '\n';
    out << '\n';
    out << "90-100: " << s90 << ", 百分比: " << ((s90) / n) * 100 << "%" << '\n';
    out << " 80-89: " << s80 << ", 百分比: " << ((s80) / n) * 100 << "%" << '\n';
    out << " 70-79: " << s70 << ", 百分比: " << ((s70) / n) * 100 << "%" << '\n';
    out << " 60-69: " << s60 << ", 百分比: " << ((s60) / n) * 100 << "%" << '\n';
    out << "  0-59: " << s0 << ", 百分比: " << ((s0) / n) * 100 << "%" << '\n';
    in.close();
    out.close();
    return 0;
}