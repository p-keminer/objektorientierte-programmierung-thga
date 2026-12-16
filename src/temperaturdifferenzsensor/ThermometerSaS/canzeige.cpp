#include "temperaturdifferenzsensor/ThermometerSaS/canzeige.h"
#include <iostream>
#include <iomanip>
#include <qobjectdefs.h>

using namespace std;

class CTemperaturfuehler;
CAnzeige::CAnzeige(CTemperaturfuehler* f, EinheitT e)
{
    fuehler = f;
    connect(fuehler,SIGNAL(benachrichtige()),this,SLOT(aktualisiere()));
    einheit = e;
}

void CAnzeige::anzeigen()
{
    double t;
    t = fuehler->getTemperatur()-273.15; // in °C
    if(einheit==Fahrenheit)
    {
        t = t*9.0/5.0 + 32.0;
        cout << "aktuelle Temperatur: " << setprecision(2) << setiosflags(ios::fixed) << t << " grad Fahrenheit\n";
    }else
    {
        cout << "aktuelle Temperatur: " << setprecision(2) << setiosflags(std::ios::fixed) << t << " grad Celsius\n";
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
