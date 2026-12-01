#include "widerstandsnetzwerke/schaltungen/Reihenschaltung.h"
#include "widerstandsnetzwerke/schaltungen/Parallelschaltung.h"
#include "widerstandsnetzwerke/bauteile/passiv/Widerstand.h"
#include "widerstandsnetzwerke/bauteile/passiv/Kondensator.h"
#include "widerstandsnetzwerke/bauteile/passiv/Spule.h"

#include <iostream>
#include <stdexcept>
#include <cmath>
#include <numbers>

using namespace std;

void ausgabe(Bauteil& b, double u, double f) {
    try {
        cout << "\nSpannung: " << u << " V\n";
        cout << "Frequenz: " << f << " Hz\n";
        cout << "Impedanz: " << b.impedanz(f) << " Ohm\n";
        cout << "Effektivstrom: " << b.strom(u, f) << " A\n";
        cout << "Komplexer Strom: " << b.strom(CComplex{u, 0}, f) << " A\n";
    } catch (const exception& e) {
        cout << e.what() << '\n';
    }
}

int main() {
    {
        cout << "\nReihenschaltung R + R\n-----------------------\n";
        Widerstand r1(100), r2(200);
        Reihenschaltung rs;
        rs.hinzufügen(&r1);
        rs.hinzufügen(&r2);
    ausgabe(rs, 10, 50);
    }
    {
        cout << "\nParallelschaltung R || R\n--------------------------\n";
        Widerstand r1(100), r2(200);
        Parallelschaltung ps;
        ps.hinzufügen(&r1);
        ps.hinzufügen(&r2);
        ausgabe(ps, 10, 50);
    }
    {
        cout << "\nRLC-Reihenschaltung\n--------------------\n";
        Widerstand r(100);
        Kondensator c(10e-6);
        Spule s(0.1);
        Reihenschaltung rs;
        rs.hinzufügen(&r);
        rs.hinzufügen(&c);
        rs.hinzufügen(&s);
        ausgabe(rs, 10, 50);
        ausgabe(rs, 10, 0);
        ausgabe(rs, 0, 50);
        ausgabe(rs, 0, 0);
    }
    {
        cout << "\nRLC-Parallelschaltung\n----------------------\n";
        Widerstand r(100);
        Kondensator c(10e-6);
        Spule s(0.1);
        Parallelschaltung ps;
        ps.hinzufügen(&r);
        ps.hinzufügen(&c);
        ps.hinzufügen(&s);
        ausgabe(ps, 10, 50);
        ausgabe(ps, 10, 0);
        ausgabe(ps, 0, 50);
        ausgabe(ps, 0, 0);
    }
    {
        cout << "\nVerschachtelte Schaltung\n-------------------------\n";
        Widerstand r1(100), r2(200), r3(200);
        Parallelschaltung ps;
        Reihenschaltung rs;
        ps.hinzufügen(&r2);
        ps.hinzufügen(&r3);
        rs.hinzufügen(&r1);
        rs.hinzufügen(&ps);
        ausgabe(rs, 10, 50);
    }
    {
        cout << "\nReihenresonanz\n----------------\n";
        Spule s(0.1);
        Kondensator c(10e-6);
        Reihenschaltung rs;
        rs.hinzufügen(&s);
        rs.hinzufügen(&c);
        double f = 1 / (2 * numbers::pi * sqrt(0.1 * 10e-6));
        ausgabe(rs, 10, f);
    }
    {
        cout << "\nParallelresonanz\n------------------\n";
        Spule s(0.1);
        Kondensator c(10e-6);
        Parallelschaltung ps;
        ps.hinzufügen(&s);
        ps.hinzufügen(&c);
        double f = 1 / (2 * numbers::pi * sqrt(0.1 * 10e-6));
        ausgabe(ps, 10, f);
    }
    {
        cout << "\nLeere Schaltungen\n-------------------\n";
        Reihenschaltung rs;
        Parallelschaltung ps;
        ausgabe(rs, 10, 50);
        ausgabe(ps, 10, 50);
    }
    {
        cout << "\nAssoziationsverwaltung\n------------------------\n";
        Widerstand r1(100), r2(100);
        Reihenschaltung rs;
        rs.hinzufügen(&r1);
        rs.hinzufügen(&r2);
        cout << "Anzahl: " << rs.get_anzahl_bauteile() << '\n';
        try {
            rs.hinzufügen(&r1);
        } catch (const exception& e) {
            cout << e.what() << '\n';
        }
        cout << "Anzahl: " << rs.get_anzahl_bauteile() << '\n';
        rs.entfernen(&r1);
        cout << "Anzahl: " << rs.get_anzahl_bauteile() << '\n';
        try {
            rs.entfernen(&r1);
        } catch (const exception& e) {
            cout << e.what() << '\n';
        }
        cout << "Anzahl: " << rs.get_anzahl_bauteile() << '\n';
    }
}
