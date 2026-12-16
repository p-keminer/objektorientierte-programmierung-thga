#include "Schachbrettmuster/Schachbrett.h"

#include <QPainter>
#include <QRectF>
#include <QMouseEvent>

double Schachbrett::rechteckbreite() {
    return (width() - ANZAHL_ABSTAENDE * ABSTAND) / double(ANZAHL_FELDER);
}

double Schachbrett::rechteckhoehe() {
    return (height() - ANZAHL_ABSTAENDE * ABSTAND) / double(ANZAHL_FELDER);
}

void Schachbrett::init_fenster() {
    resize(BREITE, BREITE);
    breite = width();
    hoehe = height();
    setWindowTitle("Schachbrettmuster");
}


void Schachbrett::einfaerben(QPainter &painter, QColor color) {
    painter.setBrush(color);
    painter.setPen(color);
}


void Schachbrett::zeichne_rechteck(QPainter &painter, const double x, const double y) {
    const double rechteck_breite = rechteckbreite();
    const double rechteck_hoehe = rechteckhoehe();
    painter.drawRect(QRectF(x,y, rechteck_breite, rechteck_hoehe));
}


void Schachbrett::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    einfaerben(painter, INAKTIV);
    for (int i = 0; i < ANZAHL_FELDER; i++) {
        double x = ABSTAND + i * (rechteckbreite() + ABSTAND);
        for (int j = 0; j < ANZAHL_FELDER; j++) {
            double y = ABSTAND + j * (rechteckhoehe() + ABSTAND);
            if (get_feld(i,j)) {
                einfaerben(painter, AKTIV);
            }
            zeichne_rechteck(painter, x, y);
            einfaerben(painter, INAKTIV);
        }
    }
}

void Schachbrett::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    QPointF mausposition = event->position();
    int i = (mausposition.x() - ABSTAND) / (rechteckbreite() + ABSTAND);
    int j = (mausposition.y() - ABSTAND) / (rechteckhoehe() + ABSTAND);
    toggle_feld(i,j);
    update();
}

// public

Schachbrett::Schachbrett()
    :breite(width()), hoehe(height())
{
    init_fenster();
    update();
}

ARRAY &Schachbrett::get_brett() {
    return brett;
}

bool &Schachbrett::get_feld(int reihe, int spalte) {
    return brett.at(reihe).at(spalte);
}

void Schachbrett::toggle_feld(int reihe, int spalte) {
    bool &feld = get_feld(reihe, spalte);
    feld = !feld;
}