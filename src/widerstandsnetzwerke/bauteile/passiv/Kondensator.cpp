#include "widerstandsnetzwerke/bauteile/passiv/Kondensator.h"
#include "komplexe_zahlen/CComplex.h"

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

CComplex Kondensator::impedanz(double frequenz) {
    if (!frequenz) return {0, -INF};
    return CComplex{0,-1} / (2*pi*frequenz*kapazitaet);
}

double Kondensator::strom(const double u_eff, const double frequenz){
    return u_eff * 2*pi*frequenz*kapazitaet;
}

CComplex Kondensator::strom(const CComplex &u_complex, double frequenz) {
    return CComplex{0,1} * (2*pi*frequenz*kapazitaet)* u_complex;
}

string Kondensator::toString() const {
    ostringstream stream;
    stream << "Kapazitaet: " << kapazitaet << " F";
    return stream.str();
}