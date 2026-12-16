#include <iostream>

#include "temperaturdifferenzsensor/ThermometerSaS/calarm.h"
#include "temperaturdifferenzsensor/ThermometerSaS/canzeige.h"
#include "temperaturdifferenzsensor/ThermometerSaS/ctemperaturfuehler.h"

int main()
{
    CTemperaturfuehler f;
    CAnzeige ac(&f),af(&f,CAnzeige::Fahrenheit);
    CAlarm a(&f,20.0);

    f.erhoeheTemperatur(5.7);
    f.erhoeheTemperatur(200.9);
}
