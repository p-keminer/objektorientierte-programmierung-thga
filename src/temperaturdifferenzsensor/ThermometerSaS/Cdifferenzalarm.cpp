#include "temperaturdifferenzsensor/ThermometerSaS/Cdifferenzalarm.h"

#include <iostream>

using namespace std;

Cdifferenzalarm::Cdifferenzalarm(CTemperaturfuehler* f1, CTemperaturfuehler* f2, double schwelle)
{
    fuehler.first = f1;
    fuehler.second = f2;
    connect(fuehler.first,
            &CTemperaturfuehler::benachrichtige,
            this,
            &Cdifferenzalarm::aktualisiere);
    connect(fuehler.second,
            &CTemperaturfuehler::benachrichtige,
            this,
            &Cdifferenzalarm::aktualisiere);

    this->schwelle = schwelle;
}

void Cdifferenzalarm::alarmieren()
{
    double t1 = fuehler.first->getTemperatur()-273.15;
    double t2 = fuehler.second->getTemperatur()-273.15;


    if(std::abs(t1 - t2) > schwelle)
    {
        cout << "A C H T U N G\n";
    }
}

void Cdifferenzalarm::setSchwelle(double s)
{
    schwelle = s;
}

void Cdifferenzalarm::aktualisiere()
{
    alarmieren();
}
