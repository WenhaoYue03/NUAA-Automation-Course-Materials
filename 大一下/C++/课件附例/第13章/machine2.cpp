#include <iostream>
#include <fstream>
#include <string>

enum VendingMachineStatus {
    NORMAL,
    LACK_OF_CHANGE,
    OUT_OF_STOCK
};

struct VendingMachine {
    VendingMachineStatus status;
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
            int statusInt;
            file >> statusInt >> change >> stock;
            status = static_cast<VendingMachineStatus>(statusInt);
        } else {
            std::cerr << "Error: Unable to open file." << std::endl;
        }
    }

    void buyCola() {
        switch (status) {
            case NORMAL:
                if (stock > 0) {
                    std::cout << "Cola dispensed. Enjoy!" << std::endl;
                    change -= 1.5; // Assuming cola costs 1.5 units
                    stock--;
                } else {
                    status = OUT_OF_STOCK;
                }
                break;
            case LACK_OF_CHANGE:
                std::cout << "Unable to dispense cola. Please refill change." << std::endl;
                break;
            case OUT_OF_STOCK:
                std::cout << "Cola out of stock. Please refill stock." << std::endl;
                break;
        }
    }

    void refillChange(double amount) {
        if (status == LACK_OF_CHANGE) {
            change += amount;
            std::cout << "Change refilled. Current change: " << change << std::endl;
        } else {
            std::cout << "Machine is not low on change. No need to refill." << std::endl;
        }
    }

    void refillStock(int amount) {
        if (status == OUT_OF_STOCK) {
            stock += amount;
            std::cout << "Stock refilled. Current stock: " << stock << std::endl;
        } else {
            std::cout << "Machine does not need stock refill." << std::endl;
        }
    }
};

int main() {
    VendingMachine vendingMachine;

    // Ð´Èë··Âô»ú×´Ì¬µ½ÎÄ¼þ
    std::ofstream outFile("vending_machine.txt");
    vendingMachine.status = VendingMachineStatus::NORMAL;
    vendingMachine.change = 10.0;
    vendingMachine.stock = 20;
    vendingMachine.saveToFile(outFile);
    outFile.close();

    // ´ÓÎÄ¼þ¶ÁÈ¡··Âô»ú×´Ì¬
    std::ifstream inFile("vending_machine.txt");
    vendingMachine.readFromFile(inFile);

    // Êä³ö¶ÁÈ¡µ½µÄ×´Ì¬
    std::cout << "Vending Machine Status:" << std::endl;
    std::cout << "Status: " << vendingMachine.status << std::endl;
    std::cout << "Change: " << vendingMachine.change << std::endl;
    std::cout << "Stock: " << vendingMachine.stock << std::endl;

    vendingMachine.buyCola(); // ³¢ÊÔ¹ºÂò¿ÉÀÖ
    vendingMachine.refillChange(10.0); // ³¢ÊÔ²¹³äÁãÇ®
    vendingMachine.refillStock(10); // ³¢ÊÔ²¹³ä¿â´æ

    inFile.close();

    return 0;
}