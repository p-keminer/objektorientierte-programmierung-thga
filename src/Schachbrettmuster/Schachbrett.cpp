#include "Schachbrettmuster/Schachbrett.h"


#include <QPainter>
#include <QRectF>
#include <QMouseEvent>


void Schachbrett::zeichne_rechteck(QPainter &painter, const double x, const double y) {
    const double rechteck_breite = RECHTECKBREITE;
    const double rechteck_hoehe = RECHTECKHOEHE;
    painter.drawRect(QRectF(x,y, rechteck_breite, rechteck_hoehe));
}

void Schachbrett::einfaerben(QPainter &painter, QColor color) {
    painter.setBrush(color);
    painter.setPen(color);
}

void Schachbrett::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    einfaerben(painter, INAKTIV);
    for (int i = 0; i < ANZAHL_FELDER; i++) {
        double x = ABSTAND + i * (RECHTECKBREITE + ABSTAND);
        for (int j = 0; j < ANZAHL_FELDER; j++) {
            double y = ABSTAND + j * (RECHTECKHOEHE + ABSTAND);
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
    int i = (mausposition.x() - ABSTAND) / (RECHTECKBREITE + ABSTAND);
    int j = (mausposition.y() - ABSTAND) / (RECHTECKHOEHE + ABSTAND);
    toggle_feld(i,j);
    update();
}


void Schachbrett::init_fenster() {
    resize(BREITE, BREITE);
    breite = width();
    hoehe = height();
    setWindowTitle("Schachbrettmuster");
}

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