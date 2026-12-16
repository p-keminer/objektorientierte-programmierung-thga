#include "temperaturdifferenzsensor/ThermometerObserver/ctemperaturfuehler.h"

CTemperaturfuehler::CTemperaturfuehler()
{
    temperatur = 273.15;
}

void CTemperaturfuehler::erhoeheTemperatur(double t)
{
    temperatur += t;
    benachrichtige();
}

void CTemperaturfuehler::erniedrigeTemperatur(double t)
{
    if(temperatur-t > 0)
    {
        temperatur -= t;
        benachrichtige();
    }
}

double CTemperaturfuehler::getTemperatur()
{
    return temperatur;
}
