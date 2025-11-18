#include "keeper.h"

int main() {
    Keeper kep;
    string choice;  
    do {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Добавить транспорт\n";
        cout << "2. Удалить объект\n";
        cout << "3. Редактировать объект\n";
        cout << "4. Сохранить в файл\n";
        cout << "5. Загрузить из файла\n";
        cout << "6. Вывести все хранимые объекты\n";
        cout << "7. Выход\n";
        cout << "Выбор: ";
        getline(cin, choice);
        if (choice == "1") {
            kep.addTransport();
        }
        else if (choice == "2") {
            kep.deleteElement();
            cout << "Элемент удален!\n";
        }
        else if (choice == "3") {
            kep.editElement();
            cout << "Элемент успешно отредактирован!\n";
        }
        else if (choice == "4") {
            kep.saveToFile();
        }
        else if (choice == "5") {
            kep.loadFromFile();
        }
        else if (choice == "6") {
            kep.printAll();
        }
        else if (choice == "7") {
            cout << "Выход...\n";
        }
        else {
            cout << "Неверный выбор!\n";
        }
        
    } while (choice != "7");
    
    return 0;
}
