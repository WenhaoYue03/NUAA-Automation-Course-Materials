#include <iostream>
#include <string>

using namespace std;

// 基类：F/A-18 平台类型
class F_A_18 {
protected:
    string platformType;
public:
    F_A_18() : platformType("F/A-18") {}
    void displayPlatformType() {
        cout << "Platform Type: " << platformType << endl;
    }
};

// 派生类：F/A-F3 18C 平台类型
class F_A_F3_18C : public F_A_18 {
protected:
    string subType;
public:
    F_A_F3_18C() : subType("F3 18C") {}
    void displaySubType() {
        cout << "Sub Type: " << subType << endl;
    }
};

// 派生类：F/A-F3 18E 平台类型
class F_A_F3_18E : public F_A_F3_18C {
public:
    F_A_F3_18E() {
        // 在构造函数中初始化平台类型和子类型
        platformType = "F/A-F3 18E";
        subType = "F3 18E";
    }
};

// 派生类：EA-A2-E18G 平台类型
class EA_A2_E18G : public F_A_F3_18E {
public:
    EA_A2_E18G() {
        // 在构造函数中初始化平台类型和子类型
        platformType = "EA-A2-E18G";
        subType = "E18G";
    }
};

int main() {
    EA_A2_E18G eaA2E18G;
    eaA2E18G.displayPlatformType(); // 调用基类的成员函数
    eaA2E18G.displaySubType();      // 调用派生类的成员函数
    return 0;
}