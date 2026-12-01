#ifndef OOP_HAUSAUFGABE_KONDENSATOR_H
#define OOP_HAUSAUFGABE_KONDENSATOR_H

#include <string>

#include "widerstandsnetzwerke/bauteile/Bauteil.h"

using std::string;

class Kondensator : public Bauteil {
private:
    double kapazitaet;
public:
    Kondensator(double kapazitaet);

    void set_kapazitaet(double kapazitaet);

    double get_kapazitaet() const {
        return kapazitaet;
    }

    CComplex impedanz(double frequenz);

    double strom(double u_eff, double frequenz) override;
    CComplex strom(const CComplex &u_complex, double frequenz);

    string toString() const override;
};


#endif //OOP_HAUSAUFGABE_KONDENSATOR_H
