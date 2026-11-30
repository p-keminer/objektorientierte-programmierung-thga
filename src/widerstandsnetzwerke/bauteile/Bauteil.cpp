#include "widerstandsnetzwerke/bauteile/Bauteil.h"

#include <stdexcept>
#include <cmath>

using std::invalid_argument, std::isfinite;


double Bauteil::validiere_attribut(const double attribut) {
    if (attribut <= 0 || !(isfinite(attribut))) throw std::invalid_argument("Ungueltiger Attributswert ");
    return attribut;
}

double Bauteil::validiere_null_oder_positiv(const double attribut) {
    if (attribut < 0) throw std::invalid_argument("Ungueltiger negativer Attributswert");
    return attribut;
}