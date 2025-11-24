#include "train.h"

Train::Train() {
    cout << "Train: конструктор по умолчанию\n";
    name = "none";
    yearOfManufacture = 0;
    numberOfCarrs = 0;
    volume = 0;
    int countRoute = 0;
    route = new string[100]();
}

Train::Train(string name, int y, int n, double v) 
    : name(name), yearOfManufacture(y), numberOfCarrs(n) {
    cout << "Train: параметризированный конструктор\n";
    volume = v;
    int countRoute = 0;
    route = new string[100]();
}
Train::~Train(){
    delete[] route;
    cout << "Train: Деструктор\n";
}
Train &Train::operator=(const Train &other){
    cout << "Train: оператор присваивания\n";
    if (this != &other) {
        name = other.name;
        yearOfManufacture = other.yearOfManufacture;
        numberOfCarrs = other.numberOfCarrs;
        volume = other.volume;
        delete[] route;
        route = new string[100]();
        for (int i = 0; i < 100; i++){
            route = other.route;
        }
    }
    return *this;
}

void Train::inputFromUser(){
    string temp;
    cout << "\n--- Добавление поезда ---\n";
    cout << "Название: "; getline(cin, name);
    for (char& c : name) {if (c == ' ') c = '_';}
    cout << "год создания: "; getline(cin, temp);
    try {
        yearOfManufacture = stoi(temp);
    } catch (...) {
        cout << "Ошибка! Используется значение по умолчанию: 0\n";
        yearOfManufacture = 0;
    }
    cout << "количество вагонов: "; getline(cin, temp);
    try {
        numberOfCarrs = stoi(temp);
    } catch (...) {
        cout << "Ошибка! Используется значение по умолчанию: 0\n";
        numberOfCarrs = 0;
    }
    cout << "Объем груза: "; getline(cin, temp);
    try {
        volume = stod(temp);
    } catch (...) {
        cout << "Ошибка! Используется значение по умолчанию: 0\n";
        volume = 0;
    }

    cout << "Города следования через пробел: ";    
    getline(cin, temp);
    stringstream ss(temp);
    countRoute = 0; 
    string city;
    while (ss >> city){
        route[countRoute] = city;
        countRoute++;
    }
    cout << "Поезд создан!\n";
}

void Train::setData(string r[], int c)
{
    countRoute = c;
    for (int i = 0; i < c; i++){
        route[i] = r[i];
    }
}

void Train::readF(ifstream &f){
    f >> name;
    string yearOfManufacture2;
    f >> yearOfManufacture2;
    yearOfManufacture = stoi(yearOfManufacture2);
    string numberOfCarrs2;
    f >> numberOfCarrs2;
    numberOfCarrs = stoi(numberOfCarrs2);
    string volum2;
    f >> volum2;
    volume = stod(volum2);

    countRoute = 0;
    string restOfLine;
    getline(f, restOfLine);
    stringstream ss(restOfLine);  
    string temp;  
    while (ss >> temp) {
        route[countRoute] = temp;
        countRoute++;}
}

void Train::saveF(ofstream &f) {
    f << "T " << name << " ";
    string yearOfManufacture2;
    yearOfManufacture2 = to_string(yearOfManufacture);
    f << yearOfManufacture2 << " ";
    string numberOfCarrs2;
    numberOfCarrs2 = to_string(numberOfCarrs);
    f << numberOfCarrs2 << " ";
    string volume2;
    volume2 = to_string(volume);
    f << volume2 << " ";
    if (countRoute > 0) {
        for (int i = 0; i < countRoute; ++i) {
            f << route[i] << " ";
        }
        f << endl;
    }
}

void Train::printData() const {
    cout << "Train: " << name << " (" << yearOfManufacture
        << "), Cars: " << numberOfCarrs << ", Volume: " << volume << " m3, ";
    if (countRoute > 0) {
        cout << "Route: ";
        for (int i = 0; i < countRoute; i++) {
            cout << route[i];
            if (i < countRoute - 1) cout << "->";
    }
    }
    cout << endl;
}

void Train::edit() {
    string choice;
    do
    {
        cout << "\n=== Редактирование машины ===\n";
        cout << "1. Название: " << name << endl;
        cout << "2. год выпуска: " << yearOfManufacture << endl;
        cout << "3. количество вагонов: " << numberOfCarrs << endl;
        cout << "4. Объем груза: " << volume << endl;
        cout << "5. маршрут следования\n";
        cout << "6. Выход из меню редактирования\n";
        cout << "выбор: ";
        getline(cin, choice);
        if (choice == "1") {
            cout << "Новое название: ";
            cin >> name;
            cin.ignore();
        }
        else if (choice == "2") {
            cout << "Новый год выпуска: ";
            cin >> yearOfManufacture;
            string yearOfManufacture2;
            yearOfManufacture = stoi(yearOfManufacture2);
            cin.ignore();
        }
        else if (choice == "3") {
            cout << "Новое количество вагонов: ";
            string numberOfCarrs2;
            cin >> numberOfCarrs2;
            numberOfCarrs = stoi(numberOfCarrs2);
            cin.ignore();
        }
        else if (choice == "4") {
            cout << "Новый объем: ";
            string volume2;
            cin >> volume2;
            volume = stoi(volume2);
            cin.ignore();
        }
        else if (choice == "5") {
        cout << "Новый маршрут следования: ";
        
        int count = 0;
        for (int i = 0; i < 100; i++) route[i] = "";
        string temp;
        getline(cin, temp);
        stringstream ss(temp);          
        while (ss >> route[count]) {count++; }
        }
        else {cout << "неверный выбор\n";}
    } while (choice != "6");
}
