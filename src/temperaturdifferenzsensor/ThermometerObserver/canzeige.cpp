#include "temperaturdifferenzsensor/ThermometerObserver/canzeige.h"
#include <iostream>
#include <iomanip>


using namespace std;

class CTemperaturfuehler;
CAnzeige::CAnzeige(CTemperaturfuehler* f, EinheitT e)
{
    fuehler = f;
    fuehler->anmelden(this);
    einheit = e;
}

void CAnzeige::anzeigen()
{
    double t;
    t = fuehler->getTemperatur()-273.15;    // Einheit °C
    if(einheit==Fahrenheit)
    {
        t = t*9.0/5.0 + 32.0;
        cout << "aktuelle Temperatur: " << setprecision(2) << setiosflags(ios::fixed) << t << " F\n";
    }else
    {
        cout << "aktuelle Temperatur: " << setprecision(2) << setiosflags(std::ios::fixed) << t << " C\n";
    }

}

void CAnzeige::setEinheit(EinheitT e)
{
    einheit = e;
}

void CAnzeige::aktualisiere()
{
    anzeigen();
}
