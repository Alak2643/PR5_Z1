#include <iostream>
#include <fstream>
#include <string>
#include "MyClass.h"

using namespace std;

void TourAgency::SetData(string name, int nights, double price) // определяем метод для передачи данных в приватные поля класса
{
    m_name = name;
    m_nights = nights;
    m_price = price;
}

void TourAgency::Print() // определяем метод для вывода информации в консоль
{
    cout << m_name << " / " << m_nights << " / " << m_price << " руб." << endl;
}

void TourAgency::ShowAvg() // определеяем мето для вывода средней стоимости поездок
{
    if (m_count > 0)
    {
        m_avgprice = m_total / m_count;
        cout << "\nСредняя стоимость выших путевок: " << m_avgprice << " руб." << endl;
    }

    m_avgprice = 0.0;
    m_total = 0.0;
    m_count = 0;
}

void TourAgency::ReadFile() // метод для начала вывода из файла
{
    ifstream fin("file.txt");

    int ID = 1;

    if (fin) // вывод данных из файла
    {
        system("cls");

        cout << "\n==== ВАШИ ПУТЕВКИ ====\n" << endl;



        while (fin >> ws && getline(fin, m_name) && fin >> m_nights >> m_price)
        {
            cout << '\t' << ID << ". / ";
            Print();
            m_total += m_price;
            m_count++;
            ID++;
        }

        fin.close();
    }
    else
        cout << "\nНе удалось открыть файл для чтения." << endl;

    ShowAvg();
}

void TourAgency::AddRecord() // добавить запись в файл
{
    ofstream fout("file.txt", ios_base::app);

    system("cls");

    cout << "\n==== ДОБАВЛЕНИЕ НОВОЙ ПУТЕВКИ ====" << endl;

    if (!fout)
    {
        cout << "\nНе удалось открыть файл для записи." << endl;
        return;
    }

    string name;
    int nights;
    double price;

    cout << "\nНазвание страны: "; // ввод названия страны
    getline(cin >> ws, name);

    while (true) // ввод о обработка кол-ва ночей
    {
        cout << "Кол-во ночей: ";
        cin >> nights;

        if (!cin.fail() && nights >= 0) break;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "\nОшибка! Введено недопустимое значение." << endl;
    }

    while (true) // ввод о обработка цены
    {
        cout << "Цена: ";
        cin >> price;

        if (!cin.fail() && price >= 0) break;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "\nОшибка! Введено недопустимое значение." << endl;
    }

    SetData(name, nights, price); // сохраняем в поля объекта
    cout << "\nДобавлено: ";
    Print();

    fout << m_name << "\n" << m_nights << " " << m_price << endl; // пишем в файл
    fout.close();
}

void TourAgency::DeleteRecord(int targetID)
{
    ifstream fin("file.txt");

    if (!fin)
    {
        cout << "\nНе удалось открыть файл для чтения." << endl;
        return;
    }

    ofstream temp("temp.txt");
    int currentID = 1;
    bool del = false;

    while (fin >> ws && getline(fin, m_name) && fin >> m_nights >> m_price)
    {
        if (currentID == targetID)
            del = true; // пропуск записи, которую нужно удалить
        else
            temp << m_name << "\n" << m_nights << " " << m_price << endl;
        
        currentID++;
    }

    fin.close();
    temp.close();

    remove("file.txt");
    rename("temp.txt", "file.txt");

    if (del)
        cout << "\nЗапись " << targetID << " удалена." << endl;
    else
        cout << "\nОшибка: запись " << targetID << " не найдена." << endl;
}

TourAgency::~TourAgency() // деструктор класса который выводи сообщение о завершении программы
{
    cout << "\nВыполнение программы завершено." << endl;
}