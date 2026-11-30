#ifndef OOP_HAUSAUFGABE_SCHALTUNG_H
#define OOP_HAUSAUFGABE_SCHALTUNG_H

#include <widerstandsnetzwerke/bauteile/Bauteil.h>

#include <vector>


using std::vector;

class Bauteil;

class Schaltung : public Bauteil {

protected:
    vector<Bauteil*> bauteile;

public:
    ~Schaltung();
    vector<Bauteil*>::iterator get_bauteil(const Bauteil* bauteil);
    void hinzufügen(Bauteil* bauteil);
    void entfernen(Bauteil* bauteil);
    void aufloesen();

    size_t get_anzahl_bauteile() const {
        return bauteile.size();
    }

    CComplex strom(const CComplex &u_complex, double frequenz) override;


};


#endif //OOP_HAUSAUFGABE_SCHALTUNG_H
