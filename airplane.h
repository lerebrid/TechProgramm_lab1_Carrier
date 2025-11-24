#ifndef AIRPLANE_H
#define AIRPLANE_H

#include "carrier.h"

class Airplane : public Carrier {
    string name;
    string type;
    int dimensions;
    string *citiesVisited;
    int countCity;

public:
    Airplane();
    Airplane(const string n, const string t, int d, double v);
    Airplane &operator=(const Airplane &other);
    ~Airplane();

    void inputFromUser() override;
    void setData(string cv[], int c);
    void readF(ifstream &f) override;
    void saveF(ofstream &f) override;
    void printData() const override;
    void edit() override;
};

#endif