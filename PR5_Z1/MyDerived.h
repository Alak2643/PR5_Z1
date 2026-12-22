#pragma once

#include "MyClass.h"

class HotTours : public TourAgency
{
private:

public:
    void ShowHotCountries(); // вывод информации о горящих путевках

    HotTours();
    ~HotTours();
};