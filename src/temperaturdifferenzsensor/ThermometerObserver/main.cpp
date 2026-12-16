#include <iostream>
#include "temperaturdifferenzsensor/ThermometerObserver/ctemperaturfuehler.h"
#include "temperaturdifferenzsensor/ThermometerObserver//calarm.h"
#include "temperaturdifferenzsensor/ThermometerObserver//canzeige.h"

int main()
{
    CTemperaturfuehler f;
    CAnzeige ac(&f),af(&f,CAnzeige::Fahrenheit);
    CAlarm a(&f,20.0);

    f.erhoeheTemperatur(5.7);
    f.erhoeheTemperatur(200.9);
}
