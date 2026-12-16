#ifndef CANZEIGE_H
#define CANZEIGE_H
#include "temperaturdifferenzsensor/ThermometerSaS/ctemperaturfuehler.h"
#include <QObject>


class CAnzeige : public QObject
{
    Q_OBJECT;
public:
    enum EinheitT {Fahrenheit,Celsius};
    CAnzeige(CTemperaturfuehler* f, EinheitT e=Celsius);
    void setEinheit(EinheitT);
public slots:
    void aktualisiere();

private:
    void anzeigen();

    CTemperaturfuehler* fuehler;
    EinheitT einheit;

};

#endif // CANZEIGE_H
