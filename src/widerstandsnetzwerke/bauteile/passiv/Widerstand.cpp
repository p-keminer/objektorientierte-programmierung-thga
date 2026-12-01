#include "widerstandsnetzwerke/bauteile/passiv/Widerstand.h"
#include "komplexe_zahlen/CComplex.h"

#include <sstream>

using std::ostringstream;


Widerstand::Widerstand(const double widerstand)
    :widerstand(0) {
    set_widerstand(widerstand);
}


void Widerstand::set_widerstand(const double widerstand) {
    this->widerstand = validiere_attribut(widerstand);
}

CComplex Widerstand::impedanz(const double frequenz) {
    return widerstand;
}

double Widerstand::strom(const double u_eff, const double frequenz){
    return u_eff / widerstand;
}

CComplex Widerstand::strom(const CComplex &u_complex, double frequenz) {
    return u_complex / impedanz();
}

string Widerstand::toString() const{
    ostringstream stream;
    stream << "Widerstand: " << widerstand << " Ohm";
    return stream.str();
}