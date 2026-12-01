#include <iostream>
#include <numbers>
#include <limits>
#include <exception>

#include "widerstandsnetzwerke/bauteile/aktiv/Spannungsquelle.h"

using namespace std;

void ausgabe(const Spannungsquelle& q) {
    cout << "Amplitude: " << q.get_amplitude() << " V\n";
    cout << "Frequenz: " << q.get_frequenz() << " Hz\n";
    cout << "Phase: " << q.get_phase() << " rad\n";
    cout << "Effektivwert: " << q.get_effektivwert() << " V\n";

    for (double t : {0.0, 0.005, 0.010, 0.015, 0.020}) {
        cout << "Spannung bei t = " << t << " s: "
             << q.get_spannung(t) << " V\n";
    }
}

int main() {
    {
        cout << "\nGleichspannungsquelle\n---------------------\n";
        Spannungsquelle q(10, 0, 0);
        ausgabe(q);
    }
    {
        cout << "\nGleichspannung mit Phase\n------------------------\n";
        Spannungsquelle q(10, 0, numbers::pi / 2);
        ausgabe(q);
    }
    {
        cout << "\nWechselspannungsquelle\n----------------------\n";
        Spannungsquelle q(10, 50, 0);
        ausgabe(q);
    }
    {
        cout << "\nWechselspannung mit Phasenverschiebung\n-------------------------------------\n";
        Spannungsquelle q(10, 50, numbers::pi / 2);
        ausgabe(q);
    }
    {
        cout << "\nNegative Phase\n--------------\n";
        Spannungsquelle q(10, 50, -numbers::pi / 2);
        ausgabe(q);
    }
    {
        cout << "\nPhasennormierung\n----------------\n";
        Spannungsquelle q(10, 50, 3 * numbers::pi / 2);
        ausgabe(q);
        q.set_phase(-3 * numbers::pi / 2);
        ausgabe(q);
    }
    {
        cout << "\nNullspannung\n------------\n";
        Spannungsquelle q(0, 50, 0);
        ausgabe(q);
        q.set_frequenz(0);
        ausgabe(q);
    }
    {
        cout << "\nNegative Amplitude\n------------------\n";
        Spannungsquelle q(-10, 50, 0);
        ausgabe(q);
    }
    {
        cout << "\nSetter\n------\n";
        Spannungsquelle q(10, 50, 0);
        q.set_amplitude(20);
        q.set_frequenz(100);
        q.set_phase(numbers::pi / 2);
        ausgabe(q);
        q.set_frequenz(0);
        ausgabe(q);
    }
    {
        cout << "\nUngueltige Frequenz im Konstruktor\n---------------------------------\n";
        try {
            Spannungsquelle q(10, -50, 0);
            ausgabe(q);
        } catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }
    {
        cout << "\nUngueltige Attribute\n--------------------\n";
        const double inf = numeric_limits<double>::infinity();
        const double nan = numeric_limits<double>::quiet_NaN();
        Spannungsquelle q(10, 50, 0);

        for (double wert : {inf, -inf, nan}) {
            cout << "\nUngueltiger Wert: " << wert << '\n';
            try {
                q.set_amplitude(wert);
            } catch (const exception& e) {
                cout << "Amplitude: " << e.what() << '\n';
            }
            try {
                q.set_frequenz(wert);
            } catch (const exception& e) {
                cout << "Frequenz: " << e.what() << '\n';
            }
            try {
                q.set_phase(wert);
            } catch (const exception& e) {
                cout << "Phase: " << e.what() << '\n';
            }
            ausgabe(q);
        }
        try {
            q.set_frequenz(-50);
        } catch (const exception& e) {
            cout << e.what() << '\n';
        }
        cout << "Frequenz nach Exception: " << q.get_frequenz() << " Hz\n";
    }
    {
        cout << "\nto_string\n---------\n";
        Spannungsquelle q(10, 50, numbers::pi / 2);
        cout << q.to_string() << '\n';
    }
}