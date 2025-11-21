#ifndef CARRIER_H
#define CARRIER_H

#include <string>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

class Carrier {
protected:
    double volume;

public:
    Carrier() : volume(0) {cout << "Carrier: конструктор по умолчанию\n";}
    virtual ~Carrier(){cout << "Carrier: деструктор по умолчанию\n";}

    virtual void inputFromUser() = 0;
    virtual void readF(ifstream& f) = 0;
    virtual void saveF(ofstream &f) = 0;
    virtual void printData() const = 0;
    virtual void edit() = 0;
    
    Carrier& operator=(const Carrier& other) {
        cout << "Carrier: оператор копирования\n";
        if (this != &other) {
            volume = other.volume;
        }
        return *this;
    }
};

#endif
