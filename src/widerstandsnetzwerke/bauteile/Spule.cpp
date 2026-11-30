#include "widerstandsnetzwerke/bauteile/Spule.h"


#include <numbers>
#include <sstream>
#include <limits>

using std::numbers::pi;
using std::ostringstream;


Spule::Spule(const double induktivitaet)
    :induktivitaet(0) {
    set_induktivitaet(induktivitaet);
}


void Spule::set_induktivitaet(const double induktivitaet) {
    this->induktivitaet = validiere_attribut(induktivitaet);
}


double Spule::strom(const double u_eff, const double frequenz){
    if (!frequenz) {
        return u_eff > 0 ? std::numeric_limits<double>::infinity() : std::numeric_limits<double>::quiet_NaN();
    }
    return u_eff / (2*pi*frequenz*induktivitaet);
}


string Spule::toString() const {
    ostringstream stream;
    stream << "Induktivitaet: " << induktivitaet << " H";
    return stream.str();
}