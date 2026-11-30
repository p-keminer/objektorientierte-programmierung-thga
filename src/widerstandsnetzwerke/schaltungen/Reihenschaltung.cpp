#include "widerstandsnetzwerke/schaltungen/Reihenschaltung.h"

#include <stdexcept>


CComplex Reihenschaltung::impedanz(double frequenz) {
    if (bauteile.empty()) throw std::invalid_argument("Impedanzberechnung fehlgeschlagen. Keine Bauteile in der Reihenschaltung!");
    CComplex impedanz_gesamt(0,0);
    for (Bauteil *bauteil : bauteile) {
        CComplex impedanz = bauteil->impedanz(frequenz);
        if (impedanz.get_betrag2() == INF) return {INF,0};
        impedanz_gesamt += impedanz;
    }
    return impedanz_gesamt;
}

double Reihenschaltung::strom(double u_eff, double frequenz) {
    return u_eff / impedanz(frequenz).get_betrag2();
}


