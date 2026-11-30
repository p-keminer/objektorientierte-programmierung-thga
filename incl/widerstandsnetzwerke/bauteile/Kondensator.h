#ifndef OOP_HAUSAUFGABE_KONDENSATOR_H
#define OOP_HAUSAUFGABE_KONDENSATOR_H

#include <string>

#include "Bauteil.h"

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

    double strom(double u_eff, double frequenz) override;
    string toString() const override;
};


#endif //OOP_HAUSAUFGABE_KONDENSATOR_H
