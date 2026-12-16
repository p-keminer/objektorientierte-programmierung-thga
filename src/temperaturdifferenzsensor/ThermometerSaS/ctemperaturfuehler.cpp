#include "temperaturdifferenzsensor/ThermometerSaS/ctemperaturfuehler.h"

CTemperaturfuehler::CTemperaturfuehler()
{
    temperatur = 273.15;
}

void CTemperaturfuehler::erhoeheTemperatur(double t)
{
    temperatur += t;
    emit benachrichtige();
}

void CTemperaturfuehler::erniedrigeTemperatur(double t)
{
    if(temperatur-t > 0)
    {
        temperatur -= t;
        emit benachrichtige();
    }
}

double CTemperaturfuehler::getTemperatur()
{
    return temperatur;
}
