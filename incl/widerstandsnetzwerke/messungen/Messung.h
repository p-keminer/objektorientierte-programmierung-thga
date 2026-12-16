#ifndef OOP_HAUSAUFGABE_MESSUNG_H
#define OOP_HAUSAUFGABE_MESSUNG_H

#include "widerstandsnetzwerke/bauteile/aktiv/Spannungsquelle.h"
#include "widerstandsnetzwerke/schaltungen/Schaltung.h"

#include <vector>
#include <fstream>
#include <filesystem>
#include <string>



namespace fs = std::filesystem;

using std::vector, std::tuple;
using std::ofstream;
using fs::path;
using std::string;

class Messung {
private:
    double sampling_rate;
    int anzahl_samples;
    vector<double> zeit;
    vector<double> spannung;
    vector<double> strom;

    Spannungsquelle &spannungsquelle;
    Bauteil &bauteil;

    template<typename T>
    void validiere_attribut(T attrbut) const;
    void verifiziere_fstheorem() const;

    void set_sampling_rate(double sampling_rate);
    void set_anzahl_samples(int anzahl_samples);

    bool verifziere_profil_AC(double sampling_rate, int anzahl_samples);

    void init_zeit();

    void berechne_spannung(double zeitpunkt);
    void berechne_strom(double i_eff, double zeitpunkt, double frequenz, double phase);
    tuple<double,double,double> sammle_parameter();

    void starte_messung();

    ofstream erstelle_datei(const string &dateiname);
    string erzeuge_dateiname();
    void schreibe_messdaten(ofstream &datei);

public:
    Messung(Spannungsquelle &quelle, Bauteil &bauteil,
        double sampling_rate=0, int anzahl_samples=0);

    tuple<vector<double>, vector<double>, vector<double>> sammle_vektoren();

    double get_sampling_rate() const {
        return sampling_rate;
    }

    int get_anzahl_samples() const {
        return anzahl_samples;
    }

    const vector<double> &get_zeit() const {
        return zeit;
    }

    const vector<double> &get_spannung() const {
        return spannung;
    }

    const vector<double> &get_strom() const {
        return strom;
    }

    string exportiere_csv();

};


#endif //OOP_HAUSAUFGABE_MESSUNG_H
