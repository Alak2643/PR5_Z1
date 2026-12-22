#pragma once

#include <string>

class TourAgency
{
protected:
    std::string m_name = "Ќе указано";
    int m_nights = 0;
    double m_price = 0.0;
    double m_total = 0.0;
    int m_count = 0;
    double m_avgprice = 0.0;

public:
    void SetData(std::string name, int nights, double price);// передача данных в приватные пол€ класса
    void Print(); // метод дл€ вывода информации на консоль
    void ShowAvg(); // вывод среднего значени€ стоимости поездок
    void ReadFile(); // начало чтени€ файла дл€ вывода на консоль
    void DeleteRecord(int targetID); // удаление записи из файла
    void AddRecord(); // добавление записи в файл

    TourAgency() = default;
    ~TourAgency();
};