#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

class TAddress {
private:
    std::string FCity;
    std::string FStreet;
    int FHouse;
    int FFlat;
public:

    TAddress(std::string ACity, std::string AStreet, int AHouse, int AFlat) {
        FCity = ACity;
        FStreet = AStreet;
        FHouse = AHouse;
        FFlat = AFlat;
    };

    std::string Get_City() { return FCity; }
    std::string Get_Street() { return FStreet; }
    int Get_House() { return FHouse; }
    int Get_Flat() { return FFlat; }

    void Set_City(std::string ACity) { FCity = ACity; }
    void Set_Street(std::string AStreet) { FStreet = AStreet; }
    void Set_House(int AHouse) { FHouse = AHouse; }
    void Set_Flat(int AFlat) { FFlat = AFlat; }


    std::string Get_Address() { return FCity + ", " + FStreet + ", " + std::to_string(FHouse) + ", " + std::to_string(FFlat); }

};

int main()
{

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    std::ifstream inFile("in.txt");
    if (!inFile.is_open()) {
        std::cout << "Не удалось открыть файл для чтения!" << std::endl;
        inFile.close();
        return 1;
    }

    
    int count{};
    inFile >> count;

    
    TAddress** arrPObjects = new TAddress * [count];

   
    for (int i = 0; i < count; i++) {
        std::string city, street;
        int house, flat;

        std::getline(inFile >> std::ws, city);
        std::getline(inFile >> std::ws, street);
        inFile >> house;
        inFile >> flat;

        
        arrPObjects[i] = new TAddress(city, street, house, flat);
    }

    
    std::ofstream outFile("out.txt");
    if (!outFile.is_open()) {
        std::cout << "Не удалось создать файл для записи!" << std::endl;
    }
    else {
        outFile << count << "\n";
        for (int i = count - 1; i >= 0; i--) {
            outFile << arrPObjects[i]->Get_Address() << "\n";
        }

        std::cout << "Файл 'out.txt' записан!" << std::endl;
    }

    
    for (int i = 0; i < count; ++i) {
        delete arrPObjects[i];
    }
    delete[] arrPObjects;  

    inFile.close();
    outFile.close();

    return 0;
}

