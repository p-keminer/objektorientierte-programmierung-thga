#ifndef CALARM_H
#define CALARM_H
#include "temperaturdifferenzsensor/ThermometerSaS/ctemperaturfuehler.h"
#include <QObject>


class CAlarm : public QObject
{
    Q_OBJECT;
public:
    CAlarm(CTemperaturfuehler* f, double schwelle=20.0);
    void setSchwelle(double s);
public slots:
    void aktualisiere();
private:
    void alarmieren();


    CTemperaturfuehler* fuehler;
    double schwelle;

};

#endif // CALARM_H
