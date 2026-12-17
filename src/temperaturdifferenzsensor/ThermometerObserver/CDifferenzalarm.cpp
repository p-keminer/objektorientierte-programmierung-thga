#include "temperaturdifferenzsensor/ThermometerObserver/CDifferenzalarm.h"

#include <iostream>
#include <iomanip>

#include "temperaturdifferenzsensor/ThermometerObserver/ctemperaturfuehler.h"

using namespace std;

CDifferenzalarm::CDifferenzalarm(CTemperaturfuehler* f1, CTemperaturfuehler* f2, double schwelle)
{
    fuehler.first = f1;
    fuehler.second = f2;
    fuehler.first->anmelden(this);
    fuehler.second->anmelden(this);
    this->schwelle = schwelle;
}

void CDifferenzalarm::alarmieren()
{
    double t1 = fuehler.first->getTemperatur()-273.15;
    double t2 = fuehler.second->getTemperatur()-273.15;


    if(abs(t1 - t2) > schwelle)
    {
        cout << "A C H T U N G\n";
    }
}

void CDifferenzalarm::setSchwelle(double s)
{
    schwelle = s;
}

void CDifferenzalarm::aktualisiere()
{
    alarmieren();
}
