#include "airplane.h"

Airplane::Airplane() {
    cout << "Airplane: конструктор по умолчанию\n";
    name = "";
    type = "none";
    dimensions = 0;
    volume = 0;
    countCity = 0;
    citiesVisited = new string[100]();
}

Airplane::Airplane(const string n, const string t, int d, double v) 
    : name(n), type(t), dimensions(d) {
    cout << "Airplane: конструктор с параметрами\n";
    volume = v;
    countCity = 0;
    citiesVisited = new string[100]();
}

Airplane &Airplane::operator=(const Airplane &other){
    cout << "Airplane: оператор копирования\n";
    if (this != &other) {
    name = other.name;
    type = other.type;
    dimensions = other.dimensions;
    volume = other.volume;
    delete[] citiesVisited;
        citiesVisited = new string[100]();
        for (int i = 0; i < 100; i++) {
            citiesVisited[i] = other.citiesVisited[i];
        }
    }
    return *this;
}

Airplane::~Airplane() {
    delete[] citiesVisited;
    cout << "Airplane: деструктор\n";
}

void Airplane::inputFromUser() {
    string temp;
    cout << "\n--- Добавление самолета ---\n";
    cout << "Название: "; getline(cin, name);
    for (char& c : name) {if (c == ' ') c = '_';}
    cout << "Тип: "; getline(cin, type);
    for (char& c : type) {if (c == ' ') c = '_';}
    cout << "Длина: "; getline(cin, temp);
    try {
        dimensions = stoi(temp);
    } catch (...) {
        cout << "Ошибка! Используется значение по умолчанию: 0\n";
        dimensions = 0;
    }
    cout << "Объем груза: "; getline(cin, temp);
    try {
        volume = stod(temp);
    } catch (...) {
        cout << "Ошибка! Используется значение по умолчанию: 0\n";
        volume = 0;
    }

    cout << "Города через пробел: ";    
    getline(cin, temp);
    stringstream ss(temp);
    countCity = 0; 
    string city;
    while (ss >> city){
        citiesVisited[countCity] = city;
        countCity++;
    }
    cout << "Самолет создан!\n";
}

void Airplane::setData(string cv[], int c){
    countCity = c;
    for (int i = 0; i < c; i++) {
        citiesVisited[i] = cv[i];
    }
}

void Airplane::readF(ifstream &f) {
    f >> type >> name;
    string dimensions2;
    f >> dimensions2;
    dimensions = stoi(dimensions2);
    string volume2;
    f >> volume2;
    volume = stod(volume2);

    string restOfLine;
    getline(f, restOfLine);
    stringstream ss(restOfLine);

    while (ss >> citiesVisited[countCity]) {countCity++; }
}

void Airplane::saveF(ofstream &f) {
    f << "A " << name << " " << type << " ";
    string dimensions2 = to_string(dimensions);    
    f << dimensions2 << " "; 
    string volume2 = to_string(volume);
    f << volume2 << " ";
    if (countCity > 0) {
        for (int i = 0; i < countCity; i++) {
            f << citiesVisited[i] << " ";
        }
    }
    f << endl;
}

void Airplane::printData() const {
    cout << "Airplane: " << name << " (" << type << "), Dimensions: "
        << dimensions << ", Volume: " << volume << " m3";
    if (!citiesVisited->empty()) {
        cout << ", Cities: ";
        for (int i = 0; i < countCity; ++i) {
            cout << citiesVisited[i];
            if (i < countCity - 1) cout << ", ";
        }
        cout << endl;
    }
}

void Airplane::edit(){
    string choice;
    do{
        cout << "\n=== Редактирование самолета ===\n";
        cout << "1. Название: " << name << endl;
        cout << "2. Тип: " << type << endl;
        cout << "3. Габариты: " << dimensions << endl;
        cout << "4. Объем груза: " << volume << endl;
        cout << "5. Доступные для доставки города: ";
        cout << "6. Выход из меню редактирования\n";
        cout << "выбор: ";

        getline(cin, choice);
        if (choice == "1") {
            cout << "Новое название: ";
            cin >> name;
            cin.ignore();
        } else if (choice == "2") {
            cout << "Новый тип: ";
            cin >> type;
            cin.ignore();
        } else if (choice == "3") {
            cout << "Новые габариты: ";
            string dimensions2;
            cin >> dimensions2;
            dimensions = stoi(dimensions2);
            cin.ignore();
        } else if (choice == "4") {
            cout << "Новый объем груза: ";
            string volume2;
            cin >> volume2;
            volume = stod(volume2);
            cin.ignore();
        } else if (choice == "5") {
        cout << "Новые города: ";
        int count = 0;
        for (int i = 0; i < 100; i++) citiesVisited[i] = "";
        string temp;
        getline(cin, temp);
        stringstream ss(temp);
        while (ss >> citiesVisited[count]) { count++;}
        }
        else {cout << "неверный выбор\n";}
    } while (choice != "6");

}