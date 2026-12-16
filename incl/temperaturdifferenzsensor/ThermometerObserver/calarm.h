#ifndef CALARM_H
#define CALARM_H
#include "temperaturdifferenzsensor/ThermometerObserver/Beobachter.h"
#include "temperaturdifferenzsensor/ThermometerObserver/ctemperaturfuehler.h"


class CAlarm : public CBeobachter
{
public:
    CAlarm(CTemperaturfuehler* f, double schwelle=20.0);
    void setSchwelle(double s);

private:
    void alarmieren();
    void aktualisiere();

    CTemperaturfuehler* fuehler;
    double schwelle;

};

#endif // CALARM_H
