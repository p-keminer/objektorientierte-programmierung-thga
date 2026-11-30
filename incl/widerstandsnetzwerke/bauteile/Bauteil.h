#ifndef OOP_HAUSAUFGABE_BAUTEIL_H
#define OOP_HAUSAUFGABE_BAUTEIL_H

#include <komplexe_zahlen/CComplex.h>

#include <string>
#include <limits>


const auto INF = std::numeric_limits<double>::infinity();
const auto NAN_ = std::numeric_limits<double>::quiet_NaN();


using std::string;

class Schaltung;

class Bauteil {
private:
    Schaltung* schaltung = nullptr;
public:
    virtual ~Bauteil();

    double validiere_attribut(double attribut);

    void setze_assoziation(Schaltung* schaltung);
    virtual CComplex impedanz(double frequenz=0) = 0;
    virtual double strom(double u_eff, double frequenz=0) = 0;
    virtual CComplex strom(const CComplex &u_complex, double frequenz) = 0;
    virtual string toString() const;
};


#endif //OOP_HAUSAUFGABE_BAUTEIL_H
