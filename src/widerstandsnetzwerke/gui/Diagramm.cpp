#include "widerstandsnetzwerke/gui/Diagramm.h"

#include <iostream>
#include <QPainter>
#include <QPen>
#include <QMouseEvent>
#include <QToolTip>

using std::pair;

namespace {
    const int ABSTAND = 60;
    const int STRICHLAENGE = 6;
    const int INTERVALLE = 10;
    const int ABSTAND_ACHSENBESCHRIFTUNG = 5;

    double finde_größtes_element(vector<double> vektor) {
    auto max_vergleich = [](double a, double b){return std::abs(a) < std::abs(b);};
    return std::abs(*std::max_element(vektor.begin(), vektor.end(), max_vergleich));
}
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

    painter.setPen(stift_koordinatensystem);
    painter.drawLine(x1,y1,x2,y2);


    const int richtung = links ? -1 : 1;
    const int strich_x = vertikal ? richtung * STRICHLAENGE : 0;
    const int strich_y = vertikal ? 0 : STRICHLAENGE;
    const int beschriftung = ABSTAND_ACHSENBESCHRIFTUNG;

    const bool messdaten_vorhanden = !zeit.empty();
    const double startwert = vertikal && messdaten_vorhanden ? (links ? u_max : i_max) : 0.0;
    const double delta = vertikal ? -2.0 * startwert / INTERVALLE : (messdaten_vorhanden ? zeit.back() / INTERVALLE : 0.0);
    const double faktor = vertikal && links ? 1.0 : 1000.0;
    const QString einheit = vertikal ? (links ? " V" : " mA") : " ms";

    const auto font = painter.fontMetrics();
    auto [abstand_x, abstand_y] = get_abstand(x1,y1,x2,y2);

    for (int i = 0; i <= INTERVALLE; i++) {
        // koordinatensystem zeichnen
        double pos_y = y1 + i * abstand_y;
        double pos_x = x1 + i * abstand_x;
        painter.drawLine(pos_x, pos_y, pos_x + strich_x, pos_y + strich_y);

        // achsenbeschriftung
        if (messdaten_vorhanden) {
            double wert = startwert + i * delta;
            if (vertikal && i * 2 == INTERVALLE) wert = 0.0;

            QString text = QString::number(wert * faktor, 'g', 3) + einheit;
            int textbreite = font.horizontalAdvance(text);

            double text_x = pos_x + strich_x + (vertikal ? (links ? -textbreite - beschriftung : beschriftung) : -textbreite / 2.0);
            double text_y = pos_y + strich_y + (vertikal ? (font.ascent() - font.descent()) / 2.0 : beschriftung + font.ascent());

            painter.drawText(QPointF(text_x, text_y), text);
        }

        // gitter zeichnen
        painter.setPen(stift_gitter);
        if (vertikal && links) painter.drawLine(x1, pos_y, breite - ABSTAND, pos_y);
        if (!vertikal) painter.drawLine(pos_x, ABSTAND, pos_x, hoehe - ABSTAND);
        painter.setPen(stift_koordinatensystem);
    }
}

pair<double, double> Diagramm::get_abstand(int x1, int y1, int x2,int y2) {
    return {(x2 - x1) / double(INTERVALLE), (y2 - y1) / double(INTERVALLE)};
}



void Diagramm::zeichne_koordinatensystem(QPainter &painter) {

    set_geometrie();
    painter.setPen(stift_koordinatensystem);

    zeichne_achse_und_grid(painter, ABSTAND,ABSTAND, ABSTAND, hoehe - ABSTAND, true);
    zeichne_achse_und_grid(painter,ABSTAND,hoehe - ABSTAND, breite - ABSTAND, hoehe -ABSTAND, false );
    zeichne_achse_und_grid(painter, breite - ABSTAND, ABSTAND, breite - ABSTAND, hoehe - ABSTAND, true, false);
}



QPointF Diagramm::transformiere_physisch_zu_pixel(const QPointF &physisch, bool Spannung) {



    double x = ABSTAND + (physisch.x() / zeit.at(zeit.size() - 1)) * (breite - 2*ABSTAND);
    double u = hoehe / 2 - (physisch.y() / u_max) * (hoehe / 2.0 - ABSTAND);
    double i = hoehe / 2 - (physisch.y() / i_max) * (hoehe / 2.0 - ABSTAND);

    return Spannung ? QPointF(x,u) : QPointF(x,i);
}

void Diagramm::zeichne_kurven(QPainter &painter) {

    QPolygonF kurve_strom, kurve_spannung;

    for (int i = 0; i < zeit.size(); i++) {
        kurve_spannung.append(transformiere_physisch_zu_pixel(QPointF(zeit.at(i), spannung.at(i))));
        kurve_strom.append(transformiere_physisch_zu_pixel(QPointF(zeit.at(i), strom.at(i)), false));
    }

        painter.setPen(stift_spannung);
        painter.drawPolyline(kurve_spannung);
        painter.setPen(stift_strom);
        painter.drawPolyline(kurve_strom);

}

void Diagramm::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    zeichne_koordinatensystem(painter);
    zeichne_kurven(painter);

}

bool vergleiche_pixel(QPointF &kurve, QPointF &maus) {
    if (std::abs(maus.x() - kurve.x()) <= 4) {
        if (std::abs(maus.y() - kurve.y()) <= 4) {
            return true;
        }
        return false;
    }
    return false;
}

void Diagramm::zeichne_tooltip(int index, QMouseEvent *event) {
    double zeitpunkt = zeit.at(index) * 1000;
    double spannungswert = spannung.at(index);
    double stromwert = strom.at(index) * 1000;
    QString text_zeit = QString::number(zeitpunkt, 'g', 3) + " ms";
    QString text_spannung = QString::number(spannungswert, 'g', 3) + " V";
    QString text_strom = QString::number(stromwert, 'g', 3) + " mA";
    QString text = text_zeit + "\n" + text_spannung + "\n" + text_strom;
    QToolTip::showText(event->globalPosition().toPoint(), text, this);
}


void Diagramm::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    QPointF mausposition = event->position();

    for (int i = 0; i < zeit.size(); i++) {
        auto spannungspunkt = transformiere_physisch_zu_pixel(QPointF(zeit.at(i), spannung.at(i)));
        auto strompunkt = transformiere_physisch_zu_pixel(QPointF(zeit.at(i), strom.at(i)), false);
        if (vergleiche_pixel(spannungspunkt, mausposition) || vergleiche_pixel(strompunkt, mausposition)) {
            zeichne_tooltip(i, event);
            return;
        }
    }
    QToolTip::hideText();
}

void Diagramm::set_messdaten(vector<double> &zeit,vector<double> &spannung, vector<double> &strom) {
    this->zeit = std::move(zeit);
    this->spannung = std::move(spannung);
    this->strom = std::move(strom);

    u_max = finde_größtes_element(this->spannung);
    i_max = finde_größtes_element(this->strom);

    update();
}


