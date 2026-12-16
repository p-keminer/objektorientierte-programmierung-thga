#ifndef OOP_HAUSAUFGABE_SCHACHBRETT_H
#define OOP_HAUSAUFGABE_SCHACHBRETT_H

#include <array>
#include <QWidget>


#define ARRAY array<array<bool,ANZAHL_FELDER>, ANZAHL_FELDER>
#define RECHTECKBREITE (width() - ANZAHL_ABSTAENDE * ABSTAND) / double(ANZAHL_FELDER)
#define RECHTECKHOEHE (height() - ANZAHL_ABSTAENDE * ABSTAND) / double(ANZAHL_FELDER)
#define INAKTIV Qt::lightGray
#define AKTIV Qt::green


namespace {
    const int ANZAHL_FELDER = 8;
    const int BREITE = 900;
    const int ABSTAND = 5;
    const int ANZAHL_ABSTAENDE = 9;
}

using std::array;

class Schachbrett : public QWidget {
private:

    int breite, hoehe;
    ARRAY brett{};

    void init_fenster();
    void einfaerben(QPainter &painter, QColor color);


    void paintEvent(QPaintEvent *event) override;
    void zeichne_rechteck(QPainter &painter, double x, double y);

    void mousePressEvent(QMouseEvent *event) override;

public:
    Schachbrett();

    ARRAY &get_brett();

    bool &get_feld(int reihe, int spalte);

    void toggle_feld(int reihe, int spalte);



};


#endif //OOP_HAUSAUFGABE_SCHACHBRETT_H
