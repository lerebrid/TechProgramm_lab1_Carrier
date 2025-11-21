#include "keeper.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>


Keeper::Keeper(){
    elements = new Carrier* [100];
    currentCount = 0;
    for (int i = 0; i < 100; i++) {
        elements[i] = nullptr;
    }
    cout << "keeper: конструктор по умолчанию\n";
}

Keeper::~Keeper() {
    cout << "keeper: деструктор по умолчанию\n";
    for (int i = 0; i < currentCount; i++) {
        delete elements[i]; 
    }
    delete[] elements;
    
}

Keeper& Keeper::operator=(const Keeper &other) {
    cout << "Keeper: оператор присваивания\n";
    if (this != &other) {
        delete[] elements;
        elements = new Carrier*[100];
        for (int i = 0; i < other.currentCount; i++) {
            elements[i] = other.elements[i];
        }
    }
    return *this;
}

void Keeper::addTransport(){
    cout << "\nВыберите тип транспорта:\n";
    cout << "1. Самолет\n";
    cout << "2. Машина\n";
    cout << "3. Поезд\n";
    cout << "Выбор: ";
    
    string choice;
    getline(cin, choice);
    Carrier* transport = nullptr;
    if (choice == "1") transport = new Airplane;
    else if (choice == "2") transport = new Car;
    else if (choice == "3") transport = new Train;
    else cout << "Неверный выбор!\n";

    if (transport) {
        transport->inputFromUser(); 
        addElement(transport);
    }
}

void Keeper::addElement(Carrier *element) {
    if (element == nullptr) {
        throw invalid_argument("Элемент создан неправильно");
    }
    elements[currentCount] = element;
    currentCount++;
}

void Keeper::deleteElement() {
    if (elements == nullptr) {
        throw runtime_error("Кипер пуст");
    }
    
    printAll();
    cout << "Введите номер удаляемого объекта: ";
    int index;
    cin >> index;
    cin.ignore();
    if (index < 0 || index > currentCount) {
        throw runtime_error("Неверный индекс");
    }
    delete elements[index];
    for (int i = index; i < currentCount; i++)
    {
        elements[i] = elements[i+1];
    }
    elements[currentCount - 1] = nullptr;
    currentCount--;
    cout << "Элемент успешно удален\n";
}

void Keeper::editElement() {
    if (elements == nullptr) {
        throw runtime_error("Кипер пуст");
    }
    printAll();
    cout << "Введите номер редактируемого объекта: ";
    int index;
    cin >> index;
    cin.ignore();
    if (index < 0 || index > currentCount) {
        throw runtime_error("Неверный индекс\n");
    }
    cout << "Редактируем элемент [" << index << "]: ";
    elements[index]->edit();
    cout << endl;
}
void Keeper::printAll() {
    if (currentCount == 0) {
        cout << "Выводить нечего\n";
        return;
    }
    cout << "keeper kept:\n";
    for (int i = 0; i < currentCount; i++) {
        cout << "Element [" << i << "]: ";
        elements[i]->printData();
        cout << endl;
    }
}

void Keeper::saveToFile() {
    cout << "Имя файла: ";
    string filename;
    getline(cin, filename);
    ofstream saveF(filename);
    if (!saveF.is_open()) {
        cerr << "Не удалось открыть " << filename << endl;
        return;
    }
    for (int i = 0; i < currentCount; i++) {
        
        if (elements[i] == nullptr) {
            cout << "ERROR: Element " << i << " is NULL during save!" << endl;
            continue;
        }
        elements[i]->saveF(saveF);  
    }
}

void Keeper::loadFromFile() {
    cout << "Имя файла: ";
    string filename;
    getline(cin, filename);
    ifstream f(filename);
    if (!f.is_open()) {
        cerr << "Не удалось открыть " << filename << endl;
        return;
    }

    string line;    
    int lineNumber = 0;
    while (f >> line) {
        lineNumber++;
        if (line.empty()) continue;
        try {
            if (line[0] == 'A') {
                    Airplane* airplane = new Airplane;
                    airplane->readF(f);
                    elements[currentCount++] = airplane;
                }
            else if (line[0] == 'C') {
                Car* car = new Car;
                car->readF(f);
                elements[currentCount++] = car;
                }      
            else if (line[0] == 'T') {
                Train* train = new Train;
                train->readF(f);
                elements[currentCount++] = train;
            }
            else {
                cerr << "строка: " << lineNumber << "Неправильный тип объекта'" << line[0] << "'\n";
            }
        }
        catch (const exception& e) {
            cerr << "Ошибка обработки строки " << lineNumber << ": " << e.what() << endl;
        }
    }
    f.close();
}
