#ifndef OOP_HAUSAUFGABE_PARALLELSCHALTUNG_H
#define OOP_HAUSAUFGABE_PARALLELSCHALTUNG_H

#include "widerstandsnetzwerke/schaltungen/Schaltung.h"

class Parallelschaltung : public Schaltung {
public:
    CComplex impedanz(double frequenz) override;
};


#endif //OOP_HAUSAUFGABE_PARALLELSCHALTUNG_H
