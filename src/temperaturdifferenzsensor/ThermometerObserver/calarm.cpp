#include "temperaturdifferenzsensor/ThermometerObserver/calarm.h"
#include <iostream>
#include <iomanip>
using namespace std;

CAlarm::CAlarm(CTemperaturfuehler* f, double schwelle)
{
    fuehler = f;
    fuehler->anmelden(this);
    this->schwelle = schwelle;
}

void CAlarm::alarmieren()
{
    double t;
    t = fuehler->getTemperatur()-273.15;
    if(t > schwelle)
    {
        cout << "A C H T U N G\n";
    }
}

void CAlarm::setSchwelle(double s)
{
    schwelle = s;
}

void CAlarm::aktualisiere()
{
    alarmieren();
}
