#include "widerstandsnetzwerke/messungen/Messung.h"
#include "widerstandsnetzwerke/bauteile/passiv/Widerstand.h"
#include "widerstandsnetzwerke/bauteile/passiv/Kondensator.h"
#include "widerstandsnetzwerke/bauteile/passiv/Spule.h"
#include "widerstandsnetzwerke/schaltungen/Reihenschaltung.h"
#include "widerstandsnetzwerke/schaltungen/Parallelschaltung.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <exception>
#include <numbers>
#include <limits>

using namespace std;

void ausgabe(const Messung& messung) {
    const auto& zeit = messung.get_zeit();
    const auto& spannung = messung.get_spannung();
    const auto& strom = messung.get_strom();

    cout << "Samplingrate: " << messung.get_sampling_rate() << " Hz\n"
         << "Anzahl Samples: " << messung.get_anzahl_samples() << '\n'
         << "Groesse Zeitvektor: " << zeit.size() << '\n'
         << "Groesse Spannungsvektor: " << spannung.size() << '\n'
         << "Groesse Stromvektor: " << strom.size() << '\n';

    // Auch bei unterschiedlich grossen Vektoren sicher ausgeben.
    const auto anzahl = min({zeit.size(), spannung.size(), strom.size()});
    const auto ausgabe_anzahl = min(anzahl, size_t{10});

    cout << '\n' << setw(15) << "Zeit [s]"
         << setw(18) << "Spannung [V]"
         << setw(18) << "Strom [A]" << '\n';

    for (size_t i = 0; i < ausgabe_anzahl; ++i) {
        cout << setw(15) << zeit[i]
             << setw(18) << spannung[i]
             << setw(18) << strom[i] << '\n';
    }

    if (anzahl > ausgabe_anzahl) cout << "...\n";
    if (!zeit.empty()) cout << "Letzter Zeitpunkt: " << zeit.back() << " s\n";
}

void teste(Spannungsquelle& quelle, Bauteil& bauteil,
           double sampling_rate, int anzahl_samples) {
    try {
        Messung messung(quelle, bauteil, sampling_rate, anzahl_samples);
        ausgabe(messung);
    } catch (const exception& e) {
        cout << e.what() << '\n';
    }
}

int main() {
    {
        cout << "\nWiderstand mit Wechselspannung\n------------------------------\n";
        Widerstand r(100);
        Spannungsquelle quelle(10, 50, 0);
        teste(quelle, r, 1000, 20);
    }
    {
        cout << "\nSpule mit Wechselspannung\n--------------------------\n";
        Spule s(0.1);
        Spannungsquelle quelle(10, 50, 0);
        teste(quelle, s, 1000, 20);
    }
    {
        cout << "\nKondensator mit Wechselspannung\n-------------------------------\n";
        Kondensator c(10e-6);
        Spannungsquelle quelle(10, 50, 0);
        teste(quelle, c, 1000, 20);
    }
    {
        cout << "\nRLC-Reihenschaltung\n-------------------\n";
        Widerstand r(100);
        Spule s(0.1);
        Kondensator c(10e-6);
        Reihenschaltung rs;
        rs.hinzufügen(&r);
        rs.hinzufügen(&s);
        rs.hinzufügen(&c);
        Spannungsquelle quelle(10, 50, numbers::pi / 2);
        teste(quelle, rs, 1000, 20);
    }
    {
        cout << "\nRLC-Parallelschaltung\n---------------------\n";
        Widerstand r(100);
        Spule s(0.1);
        Kondensator c(10e-6);
        Parallelschaltung ps;
        ps.hinzufügen(&r);
        ps.hinzufügen(&s);
        ps.hinzufügen(&c);
        Spannungsquelle quelle(10, 50, 0);
        teste(quelle, ps, 1000, 20);
    }
    {
        cout << "\nGleichspannung, manuelle Konfiguration\n-------------------------------------\n";
        Widerstand r(100);
        Spannungsquelle quelle(10, 0, 0);
        teste(quelle, r, 500, 5);
    }
    {
        cout << "\nAutomatische Konfiguration (AC)\n------------------------------\n";
        Widerstand r(100);
        Spannungsquelle quelle(10, 50, 0);
        try {
            Messung messung(quelle, r);
            ausgabe(messung);
        } catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }
    {
        cout << "\nAutomatische Konfiguration (DC)\n------------------------------\n";
        Widerstand r(100);
        Spannungsquelle quelle(10, 0, 0);
        try {
            Messung messung(quelle, r);
            ausgabe(messung);
        } catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }
    {
        cout << "\nAbtasttheorem\n-------------\n";
        Widerstand r(100);
        Spannungsquelle quelle(10, 50, 0);
        teste(quelle, r, 80, 10);
    }
    {
        cout << "\nUngueltige Messparameter\n------------------------\n";
        Widerstand r(100);
        Spannungsquelle quelle(10, 50, 0);
        cout << "Negative Samplingrate:\n";
        teste(quelle, r, -1000, 20);
        cout << "Negative Sampleanzahl:\n";
        teste(quelle, r, 1000, -20);
        cout << "Unendliche Samplingrate:\n";
        teste(quelle, r, numeric_limits<double>::infinity(), 20);
        cout << "NaN als Samplingrate:\n";
        teste(quelle, r, numeric_limits<double>::quiet_NaN(), 20);
    }
    {
        cout << "\nCSV-Export\n----------------\n";

        try {
            Widerstand r(100);
            Spannungsquelle quelle(10, 50, 0);

            Messung messung(quelle, r);

            string dateiname = messung.exportiere_csv();

            cout << "Datei erfolgreich erstellt!\n";
            cout << "Dateiname: " << dateiname << '\n';
            cout << "Anzahl Samples: "
                 << messung.get_anzahl_samples() << '\n';

        } catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }

    return 0;
}
