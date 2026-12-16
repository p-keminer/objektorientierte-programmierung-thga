#ifndef OOP_HAUSAUFGABE_DIAGRAMM_H
#define OOP_HAUSAUFGABE_DIAGRAMM_H

#include <QWidget>
#include <QPen>
#include <QObject>
#include <vector>

using std::pair;
using std::vector;

class Diagramm : public QWidget {
    Q_OBJECT

    int hoehe, breite;


    QPen stift_koordinatensystem;
    QPen stift_gitter;
    QPen stift_strom;
    QPen stift_spannung;

    vector<double> zeit;
    vector<double> spannung;
    vector<double> strom;

    double u_max, i_max;




    void set_geometrie();
    pair<double, double> get_abstand(int x1, int y1, int x2,int y2);

    void init_stift(QPen &stift, const QColor &color, int breite, Qt::PenStyle style = Qt::SolidLine);
    void init_zeichengeraete();

    QPointF transformiere_physisch_zu_pixel(const QPointF &physisch, bool Spannung=true);

    void zeichne_gitter(QPainter &painter, pair<double,double> &abstand);
    void zeichne_achse_und_grid(QPainter &painter, int x1, int y1, int x2, int y2, bool vertikal, bool links=true);
    void zeichne_koordinatensystem(QPainter &painter);
    void zeichne_kurven(QPainter &painter);
    void zeichne_tooltip(int index, QMouseEvent *event);

    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
public:
    Diagramm(QWidget *parent=nullptr);

public slots:
    void set_messdaten(vector<double> &zeit, vector<double> &spannung, vector<double> &strom);

};


#endif //OOP_HAUSAUFGABE_DIAGRAMM_H
