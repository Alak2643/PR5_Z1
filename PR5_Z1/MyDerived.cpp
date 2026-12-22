#include <iostream>
#include <fstream>
#include <string>
#include "MyDerived.h"

using namespace std;

void HotTours::ShowHotCountries()
{
    system("cls");

    cout << "\n==== СТРАНЫ С ГОРЯЩИМИ ПУТЁВКАМИ ====\n" << endl;

    ifstream fin("file.txt");

    if (!fin)
    {
        cout << "\nНе удалось открыть файл для чтения!" << endl;
        return;
    }
    
    int totalRecords = 0;

    while (fin >> ws && getline(fin, m_name) && fin >> m_nights >> m_price) // подсчет общего кол-ва записей в файле
    {
        totalRecords++;
    }
    if (totalRecords <= 0)
    {
        cout << "\nГорящих путёвок в настоящий момент нет." << endl;
        fin.close();
        return;
    }

    int hotCount = rand() % (totalRecords + 1); // генерация случайного кол-ва горящик путевок
    if (hotCount == 0)
    {
        cout << "\nГорящих путёвок в настоящий момент нет." << endl;
        fin.close();
        return;
    }
    
    fin.clear(); // возврат курсора в файле в начало
    fin.seekg(0);

    int index = 0;
    int remaining = hotCount;

    while (fin >> ws && getline(fin, m_name) && fin >> m_nights >> m_price) // вывод стран с горящими путевками
    {
        int left = totalRecords - index;

        if (remaining > 0)
        {
            if (remaining == left || (rand() % left) < remaining)
            {
                cout << '\t' << m_name << endl;
                remaining--;
            }
        }
        index++;
    }

    fin.close();
}

HotTours::HotTours() : TourAgency()
{
    srand(static_cast<unsigned>(time(nullptr)));
}

HotTours::~HotTours()
{
    remove("temp.txt");
}