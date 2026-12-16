#ifndef OOP_HAUSAUFGABE_NETZWERKSIMULATOR_H
#define OOP_HAUSAUFGABE_NETZWERKSIMULATOR_H
#include "widerstandsnetzwerke/messungen/Messung.h"

#include <QMainWindow>
#include <QObject>


namespace Ui {
    class Messungsfenster;
}

class Messungsfenster : public QMainWindow {
    Q_OBJECT
private:
    Ui::Messungsfenster *ui;


    void init_signals_and_slots();
    void sende_werte();

public:
    Messungsfenster();
    ~Messungsfenster() override;

signals:
    void werte_geaendert(double amplitude, double frequenz, double phase, int samplingrate, int samples);
};

#endif