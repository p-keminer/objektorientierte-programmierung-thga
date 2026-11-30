#include "widerstandsnetzwerke/bauteile/Kondensator.h"

#include <numbers>
#include <sstream>

using std::numbers::pi;
using std::ostringstream;


Kondensator::Kondensator(const double kapazitaet)
    :kapazitaet(0) {
    set_kapazitaet(kapazitaet);
}


void Kondensator::set_kapazitaet(const double kapazitaet) {
    this->kapazitaet = validiere_attribut(kapazitaet);
}


double Kondensator::strom(const double u_eff, const double frequenz){
    return u_eff * 2*pi*validiere_null_oder_positiv(frequenz)*kapazitaet;
}

string Kondensator::toString() const {
    ostringstream stream;
    stream << "Kapazitaet: " << kapazitaet << " F";
    return stream.str();
}