#include "temperaturdifferenzsensor/ThermometerSaS/canzeige.h"
#include "temperaturdifferenzsensor/ThermometerSaS/Cdifferenzalarm.h"
#include "temperaturdifferenzsensor/ThermometerSaS/ctemperaturfuehler.h"

int main()
{
    CTemperaturfuehler f1, f2;
    CAnzeige ac(&f1), ac2(&f2);

    Cdifferenzalarm da(&f1, &f2);

    f1.erhoeheTemperatur(5.7);
    f2.erhoeheTemperatur(5.7);
    f1.erhoeheTemperatur(200.9);
}
