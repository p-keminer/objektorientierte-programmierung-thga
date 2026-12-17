
#include "temperaturdifferenzsensor/ThermometerObserver/ctemperaturfuehler.h"
#include "temperaturdifferenzsensor/ThermometerObserver/canzeige.h"
#include "temperaturdifferenzsensor/ThermometerObserver/CDifferenzalarm.h"

int main()
{
    CTemperaturfuehler f1, f2;
    CAnzeige ac(&f1);
    CAnzeige ac2(&f2);
    //CAlarm a(&f1,20.0);
    CDifferenzalarm da(&f1, &f2, 20.0);

    f1.erhoeheTemperatur(5.7);
    f2.erhoeheTemperatur(5.7);
    f1.erhoeheTemperatur(200.9);


}
