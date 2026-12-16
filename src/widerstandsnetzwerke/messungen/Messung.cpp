#include "widerstandsnetzwerke/messungen/Messung.h"

#include <stdexcept>
#include <iostream>
#include <cmath>
#include <numbers>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <ctime>
#include <string>
#include <locale>


namespace fs = std::filesystem;
namespace cl = std::chrono;

using std::invalid_argument;
using std::cout, std::endl;
using std::isfinite;
using std::sqrt, std::sin;
using std::numbers::pi;
using std::ofstream, std::ios, std::ostringstream;
using fs::exists, fs::is_directory,
      fs::create_directories, std::filesystem::is_regular_file,
      fs::path;
using cl::system_clock;
using std::time_t, std::tm, std::localtime;
using std::put_time;
using std::locale;
const path ROOT = OOP_PROJECT_ROOT;
const path OUTPUT_MESSDATEN = ROOT / "output" / "messdaten";




template<typename T>
void Messung::validiere_attribut(T attribut) const {
    if (!isfinite(attribut)) throw invalid_argument("Samplingrate und Anzahl duerfen nicht Unenedlich oder Unbestimmt sein!");
    if (attribut <= 0) throw invalid_argument("Samplingrate und Anzahl muessen positiv sein!");
}

void Messung::verifiziere_fstheorem() const {
    auto frequenz = spannungsquelle.get_frequenz();
    if (!frequenz) return;
    if (sampling_rate <= 2*frequenz) {
        cout << "ACHTUNG: Abtasttheorem verletzt!\n"
             << "Frequenz: " << frequenz << "\n"
             << "Abtastrate: " << sampling_rate << "\n"
             << endl;
    }
}

bool Messung::verifziere_profil_AC(double sampling_rate, int anzahl_samples) {
    if (!spannungsquelle.get_frequenz()) {
        if (!sampling_rate && !anzahl_samples) {
            set_anzahl_samples(300);
            set_sampling_rate(1000);
            return false;
        }
        set_anzahl_samples(anzahl_samples);
        set_sampling_rate(sampling_rate);
        return false;
    }
    if (!sampling_rate && !anzahl_samples) {
        set_anzahl_samples(300);
        set_sampling_rate(100 * spannungsquelle.get_frequenz());
        return true;
    }
    set_anzahl_samples(anzahl_samples);
    set_sampling_rate(sampling_rate);
    return true;
}

Messung::Messung(Spannungsquelle &quelle, Bauteil &bauteil,
            double sampling_rate, int anzahl_samples)
            :sampling_rate(0), anzahl_samples(0),
             spannungsquelle(quelle), bauteil(bauteil)
{
    if (verifziere_profil_AC(sampling_rate, anzahl_samples)) verifiziere_fstheorem();
    starte_messung();
}


void Messung::set_anzahl_samples(int anzahl_samples) {
    validiere_attribut(anzahl_samples);
    this->anzahl_samples = anzahl_samples;
}

void Messung::set_sampling_rate(double sampling_rate) {
    validiere_attribut(sampling_rate);
    this->sampling_rate = sampling_rate;
}

void Messung::init_zeit() {
    double abtastintervall = 1 / sampling_rate;
    for (double i = 0; zeit.size() < anzahl_samples ; i+=abtastintervall) {
        zeit.push_back(i);
    }
}

void Messung::berechne_spannung(double zeitpunkt) {
    spannung.push_back(spannungsquelle.get_spannung(zeitpunkt));
}

void Messung::berechne_strom(double i_eff, double zeitpunkt, double frequenz, double phase) {
    if (!frequenz) {
        strom.push_back(i_eff);
        return;
    }
    strom.push_back(sqrt(2) * i_eff * sin(2*pi*frequenz*zeitpunkt + phase));
}

tuple<double,double,double> Messung::sammle_parameter() {
    double frequenz = spannungsquelle.get_frequenz();
    return {
        bauteil.strom(spannungsquelle.get_effektivwert(), frequenz),
        frequenz,
        spannungsquelle.get_phase() - bauteil.impedanz(frequenz).get_phase()
    };
}

tuple<vector<double>, vector<double>, vector<double>> Messung::sammle_vektoren() {
    return{std::move(zeit), std::move(spannung), std::move(strom)};
}

void Messung::starte_messung() {
    init_zeit();
    auto [i_effektiv, frequenz, phase_strom] = sammle_parameter();

    for (double &zeitpunkt: zeit) {
        berechne_spannung(zeitpunkt);
        berechne_strom(i_effektiv, zeitpunkt, frequenz, phase_strom);
    }

}

string Messung::erzeuge_dateiname() {

    auto jetzt = system_clock::now();
    time_t zeit = system_clock::to_time_t(jetzt);
    tm* lokale_zeit = localtime(&zeit);

    ostringstream stream;
    stream << "Messung_";
    stream << put_time(lokale_zeit, "%d.%m.%y_%H_%M_%S");
    stream << ".csv";
    return stream.str();

}

ofstream Messung::erstelle_datei(const string &dateiname) {
    if (!exists(OUTPUT_MESSDATEN)) {
        create_directories(OUTPUT_MESSDATEN);
    }
    path dateipfad = OUTPUT_MESSDATEN/dateiname;
    if (exists(dateipfad) && is_regular_file(dateipfad)) throw invalid_argument("Datei schon vorhanden!");
    return {dateipfad, ios::out};
}

void Messung::schreibe_messdaten(ofstream &datei) {
    datei.imbue(locale::classic());
    datei << "Zeit[s],Spannung[V],Strom[A]\n";
    for (auto i = 0 ; i < zeit.size(); i++) {
        datei << zeit[i] << "," << spannung[i] << "," << strom[i] << "\n";
    }

}

string Messung::exportiere_csv() {
    string dateiname = erzeuge_dateiname();
    ofstream datei = erstelle_datei(dateiname);

    if (!datei.is_open()) throw invalid_argument("Datei konnte nicht geöffnet werden!");
    schreibe_messdaten(datei);
    datei.close();
    if (!datei.good()) throw invalid_argument("Schreiben in Datei fehlgeschlagen!");

    return dateiname;
}

