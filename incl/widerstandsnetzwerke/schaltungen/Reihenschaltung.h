#ifndef OOP_HAUSAUFGABE_REIHENSCHALTUNG_H
#define OOP_HAUSAUFGABE_REIHENSCHALTUNG_H

#include "widerstandsnetzwerke/schaltungen/Schaltung.h"

class Reihenschaltung : public Schaltung {
    CComplex impedanz(double frequenz) override;
    double strom(double u_eff, double frequenz) override;
};


#endif //OOP_HAUSAUFGABE_REIHENSCHALTUNG_H
