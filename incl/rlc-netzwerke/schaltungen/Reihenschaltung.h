#ifndef OOP_HAUSAUFGABE_REIHENSCHALTUNG_H
#define OOP_HAUSAUFGABE_REIHENSCHALTUNG_H

#include "rlc-netzwerke/schaltungen/Schaltung.h"

class Reihenschaltung : public Schaltung {
public:
    CComplex impedanz(double frequenz) override;
};


#endif //OOP_HAUSAUFGABE_REIHENSCHALTUNG_H
