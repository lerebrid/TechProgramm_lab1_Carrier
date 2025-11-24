#include "car.h"

Car::Car() {
    cout << "Car: конструктор по умолчанию\n";
    yearOfManufacture = 0;
    brand = "none";
    model = "";
    volume = 0;
    countCity = 0;
    availableC = new string[100]();
    deliveryTime = new int[100]();
}

Car::Car(int y, string b, string m, double v) 
    : yearOfManufacture(y), brand(b), model(m) {
    cout << "Car: конструктор с параметрами\n";
    volume = v;
    countCity = 0;
    availableC = new string[100]();
    deliveryTime = new int[100]();
}

Car::~Car() {
    delete[] availableC;
    delete[] deliveryTime;
    cout << "Car: деструктор\n";
}

Car &Car::operator=(const Car &other){
    cout << "Car: оператор копирования\n";
    if (this != &other) {
        yearOfManufacture = other.yearOfManufacture;
        brand = other.brand;
        model = other.model;
        volume = other.volume;
        delete[] availableC;
        availableC = new string[100]();
        delete[] deliveryTime;
        deliveryTime = new int[100]();
        for (int i = 0; i < 100; i++) {
            availableC[i] = other.availableC[i];
            deliveryTime[i] = other.deliveryTime[i];
        }
    }
    return *this;
}

void Car::inputFromUser() {
    string temp;
    cout << "\n--- Добавление машины ---\n";
    cout << "брэнд: "; getline(cin, brand);
    for (char& c : brand) {if (c == ' ') c = '_';}
    cout << "модель: "; getline(cin, model);
    for (char& c : model) {if (c == ' ') c = '_';}
    cout << "Год выпуска: "; getline(cin, temp);
    try {
        yearOfManufacture = stoi(temp);
    } catch (...) {
        cout << "Ошибка! Используется значение по умолчанию: 0\n";
        yearOfManufacture = 0;
    }
    cout << "Объем груза: "; getline(cin, temp);
    try {
        volume = stod(temp);
    } catch (...) {
        cout << "Ошибка! Используется значение по умолчанию: 0\n";
        volume = 0;
    }

    cout << "Пары \"Город, количество часов доставки\" через прбел: ";    
    getline(cin, temp);
    stringstream ss(temp);
    string city;
    countCity = 0;
    while (ss >> city){
        try{
            availableC[countCity] = city;
            ss >> city;
            deliveryTime[countCity] = stoi(city);
            countCity++;
        }
        catch(...)
        {
            cout << "Ошибка ввода данных, пары город-время обнулены\n";
            delete[] availableC;
            delete[] deliveryTime;
            //new availableC[100];
            //new deliveryTime[100];
            countCity = 0;
        }
    }
    cout << "машина создана!\n";
}

void Car::setData(string av[], int dt[], int c)
{
    countCity = c;
    for (int i = 0; i < c; i++) {
        availableC[i] = av[i];
        deliveryTime[i] = dt[i];
    }
}

void Car::readF(ifstream &f) {
    f >>brand >> model;
    string yearOfManufacture2;
    f >> yearOfManufacture2;
    yearOfManufacture = stoi(yearOfManufacture2);
    string volume2;
    f >> volume2;
    volume = stod(volume2);
    
    countCity = 0;
    string restOfLine;
    getline(f, restOfLine);
    stringstream ss(restOfLine);

    while (ss >> availableC[countCity]) {
        ss >> deliveryTime[countCity];
        countCity++;
    }
}

void Car::saveF(ofstream &f) {
    f << "C " << brand << " " << model << " ";
    string temp;
    temp = to_string(yearOfManufacture);
    f << temp;
    temp = to_string(volume);
    f << " " << temp << " ";
    if (countCity > 0) {
        for (int i = 0; i < countCity; i++) {
            f << availableC[i] << " ";
        temp = to_string(deliveryTime[i]);
        f << temp << " ";
        }
    }
    f << endl;
}

void Car::printData() const {
    cout << "Car: " << brand << " " << model 
    << " (" << yearOfManufacture << "), Volume: " << volume << " m3, ";

    cout << "Available cities: ";
    for (int i = 0; i < countCity; i++) {
    cout << availableC[i] << " " << deliveryTime[i] << " ";
    }
    cout << endl;
}

void Car::edit() {
    string choice;
    do {
        cout << "\n=== Редактирование машины ===\n";
        cout << "1. Брэнд: " << brand << endl;
        cout << "2. Модель: " << model << endl;
        cout << "3. год выпуска: " << yearOfManufacture << endl;
        cout << "4. Объем груза: " << volume << endl;
        cout << "5. Доступные для доставки города\n";
        cout << "6. Выход из меню редактирования\n";
        cout << "выбор: ";

        getline(cin, choice);
        if (choice == "1") {
            cout << "Новый брэнд: ";
            cin >> brand;
            cin.ignore();
        }
        else if (choice == "2") {
            cout << "Новая модель: ";
            cin >> model;
            cin.ignore();
        }
        else if (choice == "3") {
            cout << "Новые год выпуска: ";
            string yearOfManufacture2;
            cin >> yearOfManufacture2;
            yearOfManufacture = stoi(yearOfManufacture2);
            cin.ignore();
        }
        else if (choice == "4") {
            cout << "Новый объем груза: ";
            string volume2;
            cin >> volume2;
            volume = stoi(volume2);
            cin.ignore();
        }
        else if (choice == "5") {
        cout << "Новые доступные города: ";
        for (int i = 0; i < 100; i++) {
            deliveryTime[i] = 0;
            availableC[i] = ""; } 

        countCity = 0;
        string city, time; 

        string temp;
        getline(cin, temp);
        stringstream ss(temp);
        while (ss >> city >> time) {
            availableC[countCity] = city;
            deliveryTime[countCity] = stoi(time);
            countCity++; }
        }
        else {cout << "неверный выбор\n";}
    } while (choice != "6");
}
