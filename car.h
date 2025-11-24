#ifndef CAR_H
#define CAR_H

#include "carrier.h"

class Car : public Carrier {
    int yearOfManufacture;
    string brand;
    string model;
    int countCity;
    string* availableC;
    int* deliveryTime;

public:
    Car();
    Car(int y, string b, string m, double v);
    ~Car() override;
    Car &operator=(const Car &other);

    void inputFromUser() override;
    void setData(string av[], int dt[], int c) ;
    void readF(ifstream &f) override;
    void saveF(ofstream &f) override;
    void printData() const override;
    void edit() override;
};

#endif