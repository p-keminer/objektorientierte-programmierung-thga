#ifndef OOP_HAUSAUFGABE_REIHENSCHALTUNG_H
#define OOP_HAUSAUFGABE_REIHENSCHALTUNG_H

#include "widerstandsnetzwerke/schaltungen/Schaltung.h"

class Reihenschaltung : public Schaltung {
public:
    CComplex impedanz(double frequenz) override;
};


#endif //OOP_HAUSAUFGABE_REIHENSCHALTUNG_H
