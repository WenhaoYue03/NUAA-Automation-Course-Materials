#include <iostream>
#include <fstream>
#include <string>

struct VendingMachine {
    int status;
    double change;
    int stock;

    void saveToFile(std::ofstream& file) {
        if (file.is_open()) {
            file << status << " " << change << " " << stock << std::endl;
        } else {
            std::cerr << "Error: Unable to open file." << std::endl;
        }
    }

    void readFromFile(std::ifstream& file) {
        if (file.is_open()) {
            file >> status >> change >> stock;
        } else {
            std::cerr << "Error: Unable to open file." << std::endl;
        }
    }
};

int main() {
    VendingMachine vendingMachine;

    // 写入贩卖机状态到文件
    std::ofstream outFile("vending_machine.txt");
    vendingMachine.status = 1;
    vendingMachine.change = 10.0;
    vendingMachine.stock = 20;
    vendingMachine.saveToFile(outFile);
    outFile.close();

    // 从文件读取贩卖机状态
    std::ifstream inFile("vending_machine.txt");
    vendingMachine.readFromFile(inFile);

    // 输出读取到的状态
    std::cout << "Vending Machine Status:" << std::endl;
    std::cout << "Status: " << vendingMachine.status << std::endl;
    std::cout << "Change: " << vendingMachine.change << std::endl;
    std::cout << "Stock: " << vendingMachine.stock << std::endl;

    inFile.close();

    return 0;
}