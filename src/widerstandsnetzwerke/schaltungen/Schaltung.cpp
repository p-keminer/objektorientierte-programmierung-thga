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

void Schaltung::hinzufügen(Bauteil* bauteil) {
    if (!bauteil) throw invalid_argument("Ungueltiger Zeiger!");
    if (bauteil==this) throw invalid_argument("Schaltung kann sich nciht selbst enthalten");
    if (get_bauteil(bauteil) != bauteile.end()) throw invalid_argument("Bauteil schon der Schaltung hinzugefuegt!");

    bauteil->setze_assoziation(this);
    bauteile.push_back(bauteil);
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

CComplex Schaltung::strom(const CComplex &u_complex, double frequenz) {
    auto z = impedanz(frequenz);
    if (isnan(z.get_real()) || isnan(z.get_imaginaer())) return {NAN_,NAN_};
    if (z == 0) return {NAN_,NAN_};
    if (z.get_betrag2() == INF) return {0,0};
    return u_complex / z;
}
