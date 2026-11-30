#ifndef OOP_HAUSAUFGABE_BAUTEIL_H
#define OOP_HAUSAUFGABE_BAUTEIL_H

#include <string>
#include <komplexe_zahlen/CComplex.h>


using std::string;

class Bauteil {
private:

public:
    virtual ~Bauteil() = default;

    double validiere_attribut(double attribut);
    double validiere_null_oder_positiv(double attribut);

    virtual double strom(double u_eff, double frequenz) = 0;
    virtual CComplex impedanz(const CComplex &u_complex, double frequenz) = 0;
    virtual string toString() const = 0;
};


#endif //OOP_HAUSAUFGABE_BAUTEIL_H
