#include "widerstandsnetzwerke/gui/Diagramm.h"

#include <QPainter>
#include <QPen>

using std::pair;

namespace {
    const int ABSTAND = 50;
    const int STRICHLAENGE = 6;
    const int INTERVALLE_HORIZONTAL = 14;
    const int INTERVALLE_VERTIKAL = 10;
}



void Diagramm::set_geometrie() {
    hoehe = height();
    breite = width();
}

void Diagramm::init_stift(QPen &stift,const QColor &color, int breite, Qt::PenStyle style) {
    stift.setColor(color);
    stift.setWidth(breite);
    stift.setStyle(style);
}

void Diagramm::init_zeichengeraete() {
    init_stift(stift_koordinatensystem, Qt::white, 2);
    init_stift(stift_gitter, Qt::gray, 0, Qt::DotLine);
    init_stift(stift_strom, Qt::red, 1);
    init_stift(stift_spannung, Qt::blue, 1);

}



Diagramm::Diagramm(QWidget *parent)
    :QWidget(parent), hoehe(height()), breite(width())
{
    init_zeichengeraete();
    update();
}


void Diagramm::zeichne_achse_und_grid(QPainter &painter, const int x1, const int y1, const int x2, const int y2, bool vertikal, bool links) {

    painter.drawLine(x1,y1,x2,y2);

    const int intervalle = vertikal ? INTERVALLE_VERTIKAL : INTERVALLE_HORIZONTAL;
    const int richtung = links? -1 : 1;
    const int strich_x = vertikal ? richtung * STRICHLAENGE : 0;
    const int strich_y = vertikal ? 0 : STRICHLAENGE;

    auto [abstand_x , abstand_y] = get_abstand(x1,y1,x2,y2);
    for (int i = 0; i <= intervalle; i++) {
        // koordinatensystem zeichnen
        double pos_y = y1 + i * abstand_y;
        double pos_x = x1 + i * abstand_x;
        painter.drawLine(pos_x, pos_y, pos_x + strich_x, pos_y + strich_y);

        // gitter zeichnen 2 von 3 mal
        painter.setPen(stift_gitter);
        if (vertikal && links) painter.drawLine(x1, pos_y, x2 + breite - ABSTAND*2, pos_y);
        if (!vertikal) painter.drawLine(pos_x, ABSTAND, pos_x, hoehe - ABSTAND);
        painter.setPen(stift_koordinatensystem);
    }

}

pair<double, double> Diagramm::get_abstand(int x1, int y1, int x2,int y2) {
    return {(x2 - x1) / double(INTERVALLE_HORIZONTAL), (y2 - y1) / double(INTERVALLE_VERTIKAL)};
}



void Diagramm::zeichne_koordinatensystem(QPainter &painter) {

    set_geometrie();
    painter.setPen(stift_koordinatensystem);



    zeichne_achse_und_grid(painter, ABSTAND,ABSTAND, ABSTAND, hoehe - ABSTAND, true);
    zeichne_achse_und_grid(painter,ABSTAND,hoehe / 2, breite - ABSTAND, hoehe /2, false );
    zeichne_achse_und_grid(painter, breite - ABSTAND, ABSTAND, breite - ABSTAND, hoehe - ABSTAND, true, false);



}

void Diagramm::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    zeichne_koordinatensystem(painter);

}
