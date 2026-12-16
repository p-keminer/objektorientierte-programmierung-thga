#ifndef OOP_HAUSAUFGABE_NETZWERKSIMULATOR_H
#define OOP_HAUSAUFGABE_NETZWERKSIMULATOR_H
#include "widerstandsnetzwerke/messungen/Messung.h"

#include <QMainWindow>
#include <QObject>



namespace Ui {
    class Messungsfenster;
}

class Diagramm;

class Messungsfenster : public QMainWindow {
    Q_OBJECT
private:
    Ui::Messungsfenster *ui;


    void init_signals_and_slots();


public:
    Messungsfenster();
    ~Messungsfenster() override;

    void sende_werte();
    Diagramm &get_diagramm();

signals:
    void werte_geaendert(double amplitude, double frequenz, double phase, int samplingrate, int samples);
};

#endif