#ifndef CTEMPERATURFUEHLER_H
#define CTEMPERATURFUEHLER_H
#include "temperaturdifferenzsensor/ThermometerObserver/Subjekt.h"

class CTemperaturfuehler : public CSubjekt
{
public:
    CTemperaturfuehler();

    void erhoeheTemperatur(double t);
    void erniedrigeTemperatur(double t);
    double getTemperatur();
private:
    double temperatur; // Temperatur in °C

};

#endif // CTEMPERATURFUEHLER_H
