#ifndef OOP_HAUSAUFGABE_DIAGRAMM_H
#define OOP_HAUSAUFGABE_DIAGRAMM_H

#include <QWidget>
#include <QPen>

using std::pair;

class Diagramm : public QWidget {

    int hoehe, breite;

    QPen stift_koordinatensystem;
    QPen stift_gitter;
    QPen stift_strom;
    QPen stift_spannung;

    void set_geometrie();
    pair<double, double> get_abstand(int x1, int y1, int x2,int y2);

    void init_stift(QPen &stift, const QColor &color, int breite, Qt::PenStyle style = Qt::SolidLine);
    void init_zeichengeraete();

    void zeichne_gitter(QPainter &painter, pair<double,double> &abstand);
    void zeichne_achse_und_grid(QPainter &painter, int x1, int y1, int x2, int y2, bool vertikal, bool links=true);
    void zeichne_koordinatensystem(QPainter &painter);

    void paintEvent(QPaintEvent *event) override;
public:
    Diagramm(QWidget *parent=nullptr);

};


#endif //OOP_HAUSAUFGABE_DIAGRAMM_H
