#include <iostream>
#include <string>
#include <windows.h>
#include <fstream>
#include "MyClass.h"
#include "MyDerived.h"

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    HotTours hotTours; // создаем экземпляр производного класса
    int choice = 0; // переменная для выбора пользователя

    while (true) {
        cout << "\n================ ТУРАГЕНТСТВО ================" << endl;
        cout << "1. Ваши путевки" << endl;
        cout << "2. Горящие путевки" << endl;
        cout << "3. Добавить путевку" << endl;
        cout << "4. Удалить путевку" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        cin >> choice;
        
        switch (choice) {
        case 1:
            hotTours.ReadFile();
            system("pause");
            system("cls");
            break;
        case 2:
            hotTours.ShowHotCountries();
            system("pause");
            system("cls");
            break;
        case 3:
            hotTours.AddRecord(); // весь ввод и запись теперь внутри класса
            system("pause");
            system("cls");
            break;
        case 4: {
            hotTours.ReadFile();

            int delID;
            cout << "\nВведите номер записи для удаления (0 для отмены): ";
            cin >> delID;

            if (delID > 0) {
                hotTours.DeleteRecord(delID);
            }

            system("pause");
            system("cls");

            break;
        }
        case 0:
            return 0;
        default:
            cout << "\nНеверный пункт меню! Попробуйте снова." << endl;
            break;
        }
    }
    return 0;
}