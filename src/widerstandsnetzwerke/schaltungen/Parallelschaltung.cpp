#include "widerstandsnetzwerke/schaltungen/Parallelschaltung.h"

#include <stdexcept>


CComplex Parallelschaltung::impedanz(double frequenz) {
    if (bauteile.empty()) throw std::invalid_argument("Impedanzberechnung fehlgeschlagen. Keine Bauteile in der Parallelschaltung!");
    CComplex admittanz_gesamt(0,0);
    for (Bauteil *bauteil : bauteile) {
        CComplex impedanz = bauteil->impedanz(frequenz);
        if (impedanz == 0) return{0,0};
        if (impedanz.get_betrag2() == INF) continue;
        admittanz_gesamt += 1 / impedanz;
    }
    return admittanz_gesamt == 0 ? CComplex{INF, 0} : 1 / admittanz_gesamt;
}

double Parallelschaltung::strom(double u_eff, double frequenz) {
    return u_eff / impedanz(frequenz).get_betrag2();
}

