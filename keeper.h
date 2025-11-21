#ifndef KEEPER_H
#define KEEPER_H

#include "airplane.h"
#include "car.h"
#include "train.h"
#include "carrier.h"

class Keeper {
private:
    Carrier** elements;
    int currentCount;
public:
    Keeper();
    ~Keeper();
    Keeper& operator=(const Keeper &other);
    
    void addTransport();
    void addElement(Carrier* element);
    void deleteElement();
    void editElement();
    void printAll();
    void saveToFile();
    void loadFromFile();
};
#endif
