#include "widerstandsnetzwerke/bauteile/Widerstand.h"

#include <sstream>

using std::ostringstream;


Widerstand::Widerstand(const double widerstand)
    :widerstand(0) {
    set_widerstand(widerstand);
}


void Widerstand::set_widerstand(const double widerstand) {
    this->widerstand = validiere_attribut(widerstand);
}


double Widerstand::strom(const double u_eff, const double frequenz){
    return u_eff / widerstand;
}


string Widerstand::toString() const{
    ostringstream stream;
    stream << "Widerstand: " << widerstand << " Ohm";
    return stream.str();
}