#ifndef OOP_HAUSAUFGABE_CDIFFERENZALARM_H
#define OOP_HAUSAUFGABE_CDIFFERENZALARM_H

#include "temperaturdifferenzsensor/ThermometerObserver/Beobachter.h"

#include <utility>

class CTemperaturfuehler;

class CDifferenzalarm : public CBeobachter
{
public:
    CDifferenzalarm(CTemperaturfuehler* f1 , CTemperaturfuehler* f2, double schwelle=20.0);
    void setSchwelle(double s);

private:
    void alarmieren();
    void aktualisiere();

    std::pair<CTemperaturfuehler*, CTemperaturfuehler*> fuehler;
    double schwelle;

};



#endif //OOP_HAUSAUFGABE_CDIFFERENZALARM_H
