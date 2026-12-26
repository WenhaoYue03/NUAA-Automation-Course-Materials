#include <iostream>
#include <vector>
#include <string>

using namespace std;

// 基类：舰载机
class CarrierAircraft {
protected:
    string type;
public:
    CarrierAircraft(const string& t) : type(t) {}
    virtual void describe() {
        cout << "Carrier Aircraft: " << type << endl;
    }
};

// 派生类：空警600
class AirPolice600 : public CarrierAircraft {
public:
    AirPolice600() : CarrierAircraft("Air Police 600") {}
};

// 派生类：咆哮鲨
class GrowlerShark : public CarrierAircraft {
public:
    GrowlerShark() : CarrierAircraft("Growler Shark") {}
};

// 派生类：歼-35
class J35 : public CarrierAircraft {
public:
    J35() : CarrierAircraft("J-35") {}
};

// 派生类：歼-15
class J15 : public CarrierAircraft {
public:
    J15() : CarrierAircraft("J-15") {}
};

// 派生类：直-20
class Z20 : public CarrierAircraft {
public:
    Z20() : CarrierAircraft("Z-20") {}
};

// 类：航母
class AircraftCarrier {
private:
    vector<CarrierAircraft*> aircrafts;
public:
    AircraftCarrier() {
        // 初始化舰载机
        for (int i = 0; i < 5; i++) {
            aircrafts.push_back(new AirPolice600());
            aircrafts.push_back(new GrowlerShark());
        }
        for (int i = 0; i < 24; i++) {
            aircrafts.push_back(new J35());
            aircrafts.push_back(new J15());
        }
        for (int i = 0; i < 12; i++) {
            aircrafts.push_back(new Z20());
        }
    }
    
    ~AircraftCarrier() {
        // 清理分配的内存
        for (auto aircraft : aircrafts) {
            delete aircraft;
        }
    }
    
    void listAircrafts() {
        for (auto aircraft : aircrafts) {
            aircraft->describe();
        }
    }
};

int main() {
    AircraftCarrier carrier;
    carrier.listAircrafts(); // 列出所有舰载机
    return 0;
}
