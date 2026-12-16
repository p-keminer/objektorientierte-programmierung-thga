#include "temperaturdifferenzsensor/ThermometerSaS/calarm.h"

#include <iostream>
#include <iomanip>
#include <qobjectdefs.h>

using namespace std;

class CTemperaturfuehler;
CAlarm::CAlarm(CTemperaturfuehler* f, double schwelle)
{
    fuehler = f;
    connect(fuehler,SIGNAL(benachrichtige()),this,SLOT(aktualisiere()));
    this->schwelle = schwelle;
}

void CAlarm::alarmieren()
{
    double t;
    t = fuehler->getTemperatur()-273.15;    // in °C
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
