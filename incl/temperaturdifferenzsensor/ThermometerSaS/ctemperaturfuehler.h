#ifndef CTEMPERATURFUEHLER_H
#define CTEMPERATURFUEHLER_H
#include <QObject>

class CTemperaturfuehler : public QObject
{

    Q_OBJECT;
    Q_CLASSINFO("author", "Hubert Welp")
public:
    CTemperaturfuehler();

    void erhoeheTemperatur(double t);
    void erniedrigeTemperatur(double t);
    double getTemperatur();
signals:
    void benachrichtige();

private:
    double temperatur; // Temperatur in Kelvin

};

#endif // CTEMPERATURFUEHLER_H
