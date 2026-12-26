#include <iostream>
#include <string>

using namespace std;

// 基类：航母
class AircraftCarrier {
protected:
    string type;
    int size;
    string islandShape;
public:
    AircraftCarrier(const string& t, int s, const string& is) : type(t), size(s), islandShape(is) {}
    
    void describe() {
        cout << "Aircraft Carrier Type: " << type << endl;
        cout << "Size: " << size << " meters" << endl;
        cout << "Island Shape: " << islandShape << endl;
    }
};

// 派生类：山东号航母
class ShandongCarrier : public AircraftCarrier {
private:
    string radarType;
    int radarHeight;
    int aircraftCount;
public:
    ShandongCarrier(const string& t, int s, const string& is, const string& rt, int rh, int ac) 
    : AircraftCarrier(t, s, is), radarType(rt), radarHeight(rh), aircraftCount(ac) {}
    
    void describeEnhancements() {
        cout << "Improved Features on Shandong Aircraft Carrier:" << endl;
        cout << "- Smaller size, suitable for aircraft takeoff and landing" << endl;
        cout << "- Compact island shape with reduced curvature" << endl;
        cout << "- Enhanced phased array radar with increased detection range" << endl;
        cout << "- Radar Type: " << radarType << endl;
        cout << "- Radar Height: " << radarHeight << " meters" << endl;
        cout << "- Increased Aircraft Count: " << aircraftCount << endl;
    }
};

int main() {
    ShandongCarrier shandong("Shandong", 300, "Reduced Curvature", "Phased Array", 15, 80);
    shandong.describe(); // 描述山东号航母基本信息
    shandong.describeEnhancements(); // 描述山东号航母的改进
    
    return 0;
}
