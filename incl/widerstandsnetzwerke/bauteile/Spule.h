#ifndef OOP_HAUSAUFGABE_SPULE_H
#define OOP_HAUSAUFGABE_SPULE_H

#include <string>

#include "Bauteil.h"

using std::string;

class Spule : public Bauteil {
private:
    double induktivitaet;
public:
    Spule(double induktivitaet);

    void set_induktivitaet(double induktivitaet);

    double get_induktivitaet() const {
        return induktivitaet;
    }

    double strom(double u_eff, double frequenz) override;
    string toString() const override;
};




#endif //OOP_HAUSAUFGABE_SPULE_H
