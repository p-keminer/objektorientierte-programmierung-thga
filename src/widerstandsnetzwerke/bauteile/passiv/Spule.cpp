#include "widerstandsnetzwerke/bauteile/passiv/Spule.h"
#include "komplexe_zahlen/CComplex.h"

#include <numbers>
#include <sstream>


using std::numbers::pi;
using std::ostringstream;


Spule::Spule(const double induktivitaet)
    :induktivitaet(0) {
    set_induktivitaet(induktivitaet);
}

void Spule::set_induktivitaet(const double induktivitaet) {
    this->induktivitaet = validiere_attribut(induktivitaet);
}

CComplex Spule::impedanz(const double frequenz) {
    return CComplex{0,1} * (2*pi*frequenz*induktivitaet);
}

double Spule::strom(const double u_eff, const double frequenz){
    if (!frequenz) return u_eff > 0 ? INF : NAN_;
    return u_eff / (2*pi*frequenz*induktivitaet);
}

CComplex Spule::strom(const CComplex &u_complex, double frequenz) {
    if (!frequenz) return  {NAN_, NAN_ };
    return u_complex / impedanz(frequenz);
}


string Spule::toString() const {
    ostringstream stream;
    stream << "Induktivitaet: " << induktivitaet << " H";
    return stream.str();
}