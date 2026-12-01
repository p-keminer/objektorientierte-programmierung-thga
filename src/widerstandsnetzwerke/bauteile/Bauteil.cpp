#include "widerstandsnetzwerke/bauteile/Bauteil.h"

#include <stdexcept>
#include <cmath>

#include "widerstandsnetzwerke/schaltungen/Schaltung.h"

using std::invalid_argument, std::isfinite;


Bauteil::~Bauteil() {
    if (schaltung) if (schaltung->existiert(this)) schaltung->entfernen(this);
}


double Bauteil::validiere_attribut(const double attribut) {
    if (attribut <= 0 || !(isfinite(attribut))) throw std::invalid_argument("Ungueltiger Attributswert ");
    return attribut;
}

void Bauteil::setze_assoziation(Schaltung* schaltung) {
     this->schaltung = schaltung;
}

string Bauteil::toString() const {
    return "";
}
