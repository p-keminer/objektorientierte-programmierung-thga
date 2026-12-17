#ifndef OOP_HAUSAUFGABE_CDIFFERENZALARM_H
#define OOP_HAUSAUFGABE_CDIFFERENZALARM_H

#include "temperaturdifferenzsensor/ThermometerSaS/ctemperaturfuehler.h"

#include <QObject>

class Cdifferenzalarm :public QObject
{
    Q_OBJECT;
public:
    Cdifferenzalarm(CTemperaturfuehler* f, CTemperaturfuehler* f2, double schwelle=20.0);
    void setSchwelle(double s);
public slots:
    void aktualisiere();
private:
    void alarmieren();


    std::pair<CTemperaturfuehler*,CTemperaturfuehler*> fuehler;
    double schwelle;

};



#endif //OOP_HAUSAUFGABE_CDIFFERENZALARM_H
