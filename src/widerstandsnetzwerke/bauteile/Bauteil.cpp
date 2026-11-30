#include "widerstandsnetzwerke/bauteile/Bauteil.h"

#include <stdexcept>
#include <cmath>

using std::invalid_argument, std::isfinite;


double Bauteil::validiere_attribut(const double attribut) {
    if (attribut <= 0 || !(isfinite(attribut))) throw std::invalid_argument("Ungueltiger Attributswert ");
    return attribut;
}
