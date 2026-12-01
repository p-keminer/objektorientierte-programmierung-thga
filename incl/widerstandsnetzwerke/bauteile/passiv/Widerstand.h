#ifndef OOP_HAUSAUFGABE_WIDERSTAND_H
#define OOP_HAUSAUFGABE_WIDERSTAND_H

#include <string>

#include "widerstandsnetzwerke/bauteile/Bauteil.h"

using std::string;

class Widerstand : public Bauteil {
private:
    double widerstand;

public:
    Widerstand(double widerstand);

    void set_widerstand(double widerstand);

    double get_widerstand() const {
        return widerstand;
    }

    CComplex impedanz(const double frequenz=0) override;
    double strom(double u_eff, double frequenz=0) override;
    CComplex strom(const CComplex &u_complex, double frequenz);
    string toString() const override;
};


#endif //OOP_HAUSAUFGABE_WIDERSTAND_H
