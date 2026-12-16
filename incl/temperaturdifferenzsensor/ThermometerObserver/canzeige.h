#ifndef CANZEIGE_H
#define CANZEIGE_H

#include "temperaturdifferenzsensor/ThermometerObserver/Beobachter.h"
#include "temperaturdifferenzsensor/ThermometerObserver/ctemperaturfuehler.h"


class CAnzeige : public CBeobachter
{
public:
    enum EinheitT {Fahrenheit,Celsius};
    CAnzeige(CTemperaturfuehler* f, EinheitT e=Celsius);
    void setEinheit(EinheitT);

private:
    void anzeigen();
    void aktualisiere();

    CTemperaturfuehler* fuehler;
    EinheitT einheit;

};

#endif // CANZEIGE_H
