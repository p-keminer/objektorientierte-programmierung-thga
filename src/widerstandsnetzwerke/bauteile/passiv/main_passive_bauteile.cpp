#include <iostream>
#include <iomanip>
#include <vector>


#include "widerstandsnetzwerke/bauteile/passiv/Kondensator.h"
#include "widerstandsnetzwerke/bauteile/passiv/Spule.h"
#include "widerstandsnetzwerke/bauteile/passiv/Widerstand.h"

using namespace std;

int main(){
    Widerstand r(47000.0);       // 47 kOhm
    Spule s(0.1);      // 100 mH
    Kondensator c(10.0e-6);      // 10 µF
    double spannung = 10.0;      // Volt
    double frequenz = 50.0;      // Hertz

    vector<Bauteil*> bauteile = { &r, &c, &s };

    cout << "\nSpannung: " << spannung << " V, Frequenz: "
         << frequenz << " Hz" << endl;
    for (auto b : bauteile){
        cout << "  " << setw(15) << left << b->toString() << " : ";
        cout << b->strom(spannung, frequenz) << " A\n";
    }

    cout << "\nUngueltige Werte \n------------------\n";

    try {
        Widerstand test(-100);
    } catch (const std::exception& e) {
        cout << "Negativer Widerstand: " << e.what() << endl;
    }

    try {
        Widerstand test(0);
    } catch (const std::exception& e) {
        cout << "Widerstand 0 Ohm: " << e.what() << endl;
    }

    try {
        Kondensator test(-0.001);
    } catch (const std::exception& e) {
        cout << "Negative Kapazitaet: " << e.what() << endl;
    }

    try {
        Kondensator test(0);
    } catch (const std::exception& e) {
        cout << "Kapazitaet 0 F: " << e.what() << endl;
    }

    try {
        Spule test(-0.1);
    } catch (const std::exception& e) {
        cout << "Negative Induktivitaet: " << e.what() << endl;
    }

    try {
        Spule test(0);
    } catch (const std::exception& e) {
        cout << "Induktivitaet 0 H: " << e.what() << endl;
    }

    cout << "\nNicht endliche Kennwerte \n--------------------------\n";

    try {
        Widerstand test(std::numeric_limits<double>::infinity());
    } catch (const std::exception& e) {
        cout << "Unendlicher Widerstand: " << e.what() << endl;
    }

    try {
        Spule test(std::numeric_limits<double>::quiet_NaN());
    } catch (const std::exception& e) {
        cout << "Induktivitaet NaN: " << e.what() << endl;
    }

    cout << "\nGleichspannung \n---------------\n";

    cout << "Widerstand: " << r.strom(10, 0) << " A\n";
    cout << "Kondensator: " << c.strom(10, 0) << " A\n";
    cout << "Spule: " << s.strom(10, 0) << " A\n";
    cout << "Spule (0.5 V): " << s.strom(0.5, 0) << " A\n";

    cout << "\nSpannung 0 V \n--------------\n";

    cout << "Widerstand: " << r.strom(0, 50) << " A\n";
    cout << "Kondensator: " << c.strom(0, 50) << " A\n";
    cout << "Spule: " << s.strom(0, 50) << " A\n";

    cout << "\nSpannung und Frequenz 0 \n------------------------\n";

    cout << "Widerstand: " << r.strom(0, 0) << " A\n";
    cout << "Kondensator: " << c.strom(0, 0) << " A\n";
    cout << "Spule: " << s.strom(0, 0) << " A\n";

    cout << "\nKomplexe Impedanz\n------------------\n";

    for (auto b : bauteile) {
        cout << b->toString() << " : "
             << b->impedanz(50) << " Ohm\n";
    }

    cout << "\nKomplexer Strom (10 + 0j V)\n---------------------------\n";

    CComplex u1{10, 0};

    for (auto b : bauteile) {
        cout << b->toString() << " : "
             << b->strom(u1, 50) << " A\n";
    }

    cout << "\nKomplexer Strom (10 + 5j V)\n---------------------------\n";

    CComplex u2{10, 5};

    for (auto b : bauteile) {
        cout << b->toString() << " : "
             << b->strom(u2, 50) << " A\n";
    }

    cout << "\nImpedanz bei 0 Hz\n------------------\n";

    for (auto b : bauteile) {
        cout << b->toString() << " : "
             << b->impedanz(0) << " Ohm\n";
    }

    cout << "\nKomplexer Strom bei 0 Hz\n";
    cout << "------------------------\n";

    for (auto b : bauteile) {
        cout << b->toString() << " : "
             << b->strom(u1, 0) << " A\n";
    }

    cout << "\nKomplexer Strom bei 0 V\n-----------------------\n";

    CComplex u0{0, 0};

    for (auto b : bauteile) {
        cout << b->toString() << " : "
             << b->strom(u0, 50) << " A\n";
    }

    cout << "\nSpannung und Frequenz 0\n-----------------------\n";

    for (auto b : bauteile) {
        cout << b->toString() << " : "
             << b->strom(u0, 0) << " A\n";
    }
}
