#ifndef OOP_HAUSAUFGABE_SCHALTUNG_H
#define OOP_HAUSAUFGABE_SCHALTUNG_H

#include <widerstandsnetzwerke/bauteile/Bauteil.h>

#include <vector>


using std::vector;

class Bauteil;

class Schaltung : public Bauteil {
private:
    vector<Bauteil*>::iterator get_bauteil(const Bauteil* bauteil);
    void verifiziere_zyklische_assoziation(Bauteil* bauteil) ;
protected:
    vector<Bauteil*> bauteile;

public:
    ~Schaltung();

    void hinzufügen(Bauteil* bauteil);
    void entfernen(Bauteil* bauteil);
    void aufloesen();
    bool existiert(Bauteil* bauteil);

    size_t get_anzahl_bauteile() const {
        return bauteile.size();
    }

    CComplex strom(const CComplex &u_complex, double frequenz) override;
    double strom(double u_eff, double frequenz) override;

};


#endif //OOP_HAUSAUFGABE_SCHALTUNG_H
