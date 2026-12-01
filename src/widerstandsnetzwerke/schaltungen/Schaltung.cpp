#include "widerstandsnetzwerke/schaltungen/Schaltung.h"

#include <stdexcept>
#include <algorithm>
#include <iterator>
#include <cmath>



using std::invalid_argument;
using std::ranges::find;
using std::isnan;

Schaltung::~Schaltung() {
    aufloesen();
}

vector<Bauteil*>::iterator Schaltung::get_bauteil(const Bauteil* bauteil) {
    return find(bauteile, bauteil);
}

void Schaltung::verifiziere_zyklische_assoziation(Bauteil* bauteil) {
    Bauteil* aktuell = this;

    while (aktuell) {
        if (aktuell == bauteil) throw invalid_argument("Zyklische Assoziation nicht erlaubt!");
        aktuell = aktuell->schaltung;
    }
}

void Schaltung::hinzufügen(Bauteil* bauteil) {
    if (!bauteil) throw invalid_argument("Ungueltiger Zeiger!");
    if (get_bauteil(bauteil) != bauteile.end()) throw invalid_argument("Bauteil schon der Schaltung hinzugefuegt!");
    if (bauteil->schaltung) throw std::invalid_argument("Bauteil schon in anderer Schaltung!");
    verifiziere_zyklische_assoziation(bauteil);

    bauteile.push_back(bauteil);
    bauteil->setze_assoziation(this);
}

void Schaltung::entfernen(Bauteil* bauteil) {
    if (!bauteil) throw invalid_argument("Ungueltiger Zeiger!");
    auto it = get_bauteil(bauteil);
    if (it == bauteile.end()) throw invalid_argument("Bauteil nicht in der Schaltung vorhanden!");

    bauteil->setze_assoziation(nullptr);
    bauteile.erase(it);
}

void Schaltung::aufloesen() {
    while (!bauteile.empty()) entfernen(bauteile.back());
}

bool Schaltung::existiert(Bauteil *bauteil) {
    if (get_bauteil(bauteil) != bauteile.end()) return true;
    return false;
}

double Schaltung::strom(double u_eff, double frequenz) {
    return u_eff / impedanz(frequenz).get_betrag2();
}


CComplex Schaltung::strom(const CComplex &u_complex, double frequenz) {
    auto z = impedanz(frequenz);
    if (isnan(z.get_real()) || isnan(z.get_imaginaer())) return {NAN_,NAN_};
    if (z == 0) return {NAN_,NAN_};
    if (z.get_betrag2() == INF) return {0,0};
    return u_complex / z;
}
