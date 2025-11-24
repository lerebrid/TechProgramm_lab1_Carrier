#ifndef TRAIN_H
#define TRAIN_H

#include "carrier.h"

class Train : public Carrier {
    string name;
    int yearOfManufacture;
    int numberOfCarrs;
    string *route;
    int countRoute;

public:
    Train();
    Train(string name, int y, int n, double v);
    Train &operator=(const Train &other);
    ~Train() override;

    void inputFromUser() override;
    void setData(string r[], int c) ;
    void readF(ifstream &f) override;
    void saveF(ofstream &f) override;
    void printData() const override;
    void edit() override;
};

#endif