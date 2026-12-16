<a name="top"></a>

<div align="center">

# Objektorientierte Programmierung

---

Dieses Repository dient den Hausaufgaben und der Klausurvorbereitung für das Modul
Objektorientierte Programmierung. 



### **Studentisches Lernprojekt - Keine offizielle Hochschulvorlage, oder Musterlösung!**


[![Einstieg](https://img.shields.io/badge/Einstieg-24292f?style=for-the-badge)](#einstieg)
[![Struktur](https://img.shields.io/badge/Struktur-24292f?style=for-the-badge)](#struktur)
[![UML-Klassendiagramm](https://img.shields.io/badge/UML_Klassendiagramm-24292f?style=for-the-badge)](#uml)



---
**Stand: 16.12.2026** - In Bearbeitung

</div>

---

<a name="einstieg"></a>

## Einstieg

---

### Voraussetzungen

---
| Werkzeug | Anforderung | Lokales Setup unter Windows                  |
| --- | --- |----------------------------------------------|
| C++-Compiler | Unterstützung für `C++20` | MinGW-w64 mit GCC 13.1.0 aus Qt-Installation |
| CMake | Version `4.2` oder neuer | CMake 4.3.1 aus `CLion`                      |
| Ninja | Build mit `-G Ninja` | Ninja 1.13.2 aus `CLion`                     |
| CTest | Ausführen der automatisierten Tests | In `CMake` enthalten                         |
| Qt Widgets | Qt 6 für die grafische Anwendung | Qt 6.12.0 für MinGW-w64 |


> Qt liefert den MinGW-Compiler und Qt Widgets für die Hausaufgabe RLC-Netzwerke. CMake bietet `main_widerstandsnetzwerke` an, wenn Qt 6 Widgets verfügbar ist. Konsolenprogramme und Tests lassen sich ohne Qt bauen.

---

### Bauen und Testen

```shell
 # CMake, CTest und MinGW in PowerShell verfügbar machen
 $env:Path = "$env:LOCALAPPDATA\Programs\CLion\bin\cmake\win\x64\bin;C:\Qt\Tools\mingw1310_64\bin;$env:Path"

 # Hauptprogramme und Testprogramme kompilieren
 cmake --build cmake-build-debug

 # Alle registrierten Tests ausführen
 ctest --test-dir cmake-build-debug --output-on-failure --no-tests=error

 # Hauptprogramme starten
 $env:Path = "$env:LOCALAPPDATA\Programs\CLion\bin\cmake\win\x64\bin;C:\Qt\Tools\mingw1310_64\bin;$env:Path"
 cmake --build cmake-build-debug --target run_all

 # Isolierte Tests durchführen (CBankkunde)
 ctest --test-dir cmake-build-debug -R '^CBankkunde$' --output-on-failure

```

---

<a name="struktur"></a>

## Struktur

---

```text
OOP/
├── src/
│   ├── kontoverwaltung/
│   │   ├── konten/
│   │   │   ├── CGirokonto.cpp
│   │   │   ├── CKonto.cpp
│   │   │   └── CSparbuch.cpp
│   │   ├── kunden/
│   │   │   ├── CBankkunde.cpp
│   │   │   └── CKunde.cpp
│   │   └── main_kontoverwaltung.cpp
│   ├── komplexe_zahlen/
│   │   ├── CComplex.cpp
│   │   ├── CComplexReader.cpp
│   │   └── main_CComplex.cpp
│   ├── funktionstemplates/
│   │   └── main_funktionstemplates.cpp
│   ├── widerstandsnetzwerke/
│   │   ├── bauteile/
│   │   │   ├── aktiv/
│   │   │   │   ├── main_aktive_bauteile.cpp
│   │   │   │   └── Spannungsquelle.cpp
│   │   │   ├── passiv/
│   │   │   │   ├── Kondensator.cpp
│   │   │   │   ├── main_passive_bauteile.cpp
│   │   │   │   ├── Spule.cpp
│   │   │   │   └── Widerstand.cpp
│   │   │   └── Bauteil.cpp
│   │   ├── gui/
│   │   │   ├── Diagramm.cpp
│   │   │   └── Messungsfenster.cpp
│   │   ├── messungen/
│   │   │   ├── main_messungen.cpp
│   │   │   └── Messung.cpp
│   │   ├── schaltungen/
│   │   │   ├── main_schaltungen.cpp
│   │   │   ├── Parallelschaltung.cpp
│   │   │   ├── Reihenschaltung.cpp
│   │   │   └── Schaltung.cpp
│   │   └── main_widerstandsnetzwerke.cpp
│   └── Schachbrettmuster/
│       ├── main_schachbrett.cpp
│       └── Schachbrett.cpp
├── incl/
│   ├── kontoverwaltung/
│   │   ├── konten/
│   │   │   ├── CGirokonto.h
│   │   │   ├── CKonto.h
│   │   │   └── CSparbuch.h
│   │   └── kunden/
│   │       ├── originale/
│   │       │   └── CKunde.h
│   │       ├── CBankkunde.h
│   │       └── CKunde.h
│   ├── komplexe_zahlen/
│   │   ├── CComplex.h
│   │   └── CComplexReader.h
│   ├── funktionstemplates/
│   │   └── main_funktionstemplates.h
│   ├── widerstandsnetzwerke/
│   │   ├── bauteile/
│   │   │   ├── aktiv/
│   │   │   │   └── Spannungsquelle.h
│   │   │   ├── passiv/
│   │   │   │   ├── Kondensator.h
│   │   │   │   ├── Spule.h
│   │   │   │   └── Widerstand.h
│   │   │   └── Bauteil.h
│   │   ├── gui/
│   │   │   ├── Diagramm.h
│   │   │   └── Messungsfenster.h
│   │   ├── messungen/
│   │   │   └── Messung.h
│   │   └── schaltungen/
│   │       ├── Parallelschaltung.h
│   │       ├── Reihenschaltung.h
│   │       └── Schaltung.h
│   └── Schachbrettmuster/
│       └── Schachbrett.h
├── tests/
│   ├── kontoverwaltung/
│   │   ├── test_CBankkunde.cpp
│   │   ├── test_CGirokonto.cpp
│   │   ├── test_CKonto.cpp
│   │   ├── test_CKunde.cpp
│   │   └── test_CSparbuch.cpp
│   ├── komplexe_zahlen/
│   │   ├── test_CComplex.cpp
│   │   └── test_CComplexReader.cpp
│   └── widerstandsnetzwerke/
│       └── bauteile/
│           ├── aktiv/
│           │   └── .gitkeep
│           └── passiv/
│               └── .gitkeep
├── ui/
│   ├── widerstandsnetzwerke/
│   │   └── Messungsfenster.ui
│   └── .gitkeep
├── assets/
│   ├── icon.png
│   ├── resources.qrc
│   ├── spin-down.png
│   └── spin-up.png
├── output/
│   └── messdaten/
├── .gitignore
├── .gitlab-ci.yml
├── CMakeLists.txt
└── README.md
```


---

<a name="uml"></a>

## UML-Klassendiagramm RLC-Netzwerke

---

```mermaid
classDiagram
    direction TB

    class Bauteil {
        <<abstract>>
        +impedanz(double frequenz) CComplex*
        +strom(double u_eff, double frequenz) double*
        +strom(const CComplex& u_complex, double frequenz) CComplex*
        +toString() string
    }

    class CComplex {
        -double real
        -double imaginaer
        -double betrag
        -double phase
        +get_real(short nachkommastellen) double
        +get_imaginaer(short nachkommastellen) double
        +get_betrag2() double
        +get_phase(short nachkommastellen) double
    }

    class Schaltung {
        <<abstract>>
        #vector~Bauteil*~ bauteile
        +hinzufügen(Bauteil* bauteil) void
        +entfernen(Bauteil* bauteil) void
        +aufloesen() void
        +existiert(Bauteil* bauteil) bool
        +get_anzahl_bauteile() size_t
    }

    class Reihenschaltung {
        +impedanz(double frequenz) CComplex
    }

    class Parallelschaltung {
        +impedanz(double frequenz) CComplex
    }

    class Widerstand {
        -double widerstand
        +Widerstand(double widerstand)
        +get_widerstand() double
        +impedanz(double frequenz) CComplex
    }

    class Spule {
        -double induktivitaet
        +Spule(double induktivitaet)
        +get_induktivitaet() double
        +impedanz(double frequenz) CComplex
    }

    class Kondensator {
        -double kapazitaet
        +Kondensator(double kapazitaet)
        +get_kapazitaet() double
        +impedanz(double frequenz) CComplex
    }

    class Spannungsquelle {
        -double amplitude
        -double frequenz
        -double phase
        +get_spannung(double t) double
        +get_effektivwert() double
    }

    class Messung {
        -double sampling_rate
        -int anzahl_samples
        -vector~double~ zeit
        -vector~double~ spannung
        -vector~double~ strom
        +sammle_vektoren()
        +exportiere_csv() string
    }

    class QWidget {
        <<Qt>>
    }

    class QMainWindow {
        <<Qt>>
    }

    class Messungsfenster {
        +sende_werte() void
        +get_diagramm() Diagramm&
        +werte_geaendert(amplitude, frequenz, phase, samplingrate, samples)
    }

    class Diagramm {
        -vector~double~ zeit
        -vector~double~ spannung
        -vector~double~ strom
        +set_messdaten(zeit, spannung, strom) void
    }

    Bauteil <|-- Schaltung
    Bauteil <|-- Widerstand
    Bauteil <|-- Spule
    Bauteil <|-- Kondensator
    Schaltung <|-- Reihenschaltung
    Schaltung <|-- Parallelschaltung
    Bauteil "0..*" --o "0..1" Schaltung : gehört zu
    Messung "0..*" --> "1" Spannungsquelle : verwendet
    Messung "0..*" --> "1" Bauteil : misst
    Bauteil ..> CComplex : Impedanz und komplexer Strom
    Messung ..> CComplex : nutzt Impedanzphase

    QWidget <|-- QMainWindow
    QWidget <|-- Diagramm
    QMainWindow <|-- Messungsfenster
    Messungsfenster "0..1" *-- "1" Diagramm : enthält
```


---

## UML-Klassendiagramm Komplexe Zahlen

---

```mermaid
classDiagram
    direction LR

    class CComplexReader {
        -vector~CComplex~ komplexe_zahlen
        +get_komplexe_zahlen() vector~CComplex~&
        +constant_reader(istream& stream) void
        +finde_minmax() Iteratorpaar
        +finde_kleinstes_element() Iterator
        +finde_groesstes_element() Iterator
        +finde_komplexe_zahl(const CComplex& zahl) Iterator
        +finde_komplexe_zahl(double real, double imaginaer) Iterator
        +finde_komplexe_zahl(const string& zahl) Iterator
        +sortiere_vektor(bool aufsteigend) void
        +verschiebe_komplexe_zahlen() vector~CComplex~
    }

    class CComplex {
        -double real
        -double imaginaer
        -double betrag
        -double phase
        -standardisiere(double zahl, short nachkommastellen) double
        -get_imag_string() string
        -berechne_betrag() double
        -berechne_phase() double
        -aktualisiere_betrag_phase() void
        -aktualisiere_real_imaginaer() void
        +CComplex(const string& eingabe)
        +CComplex(double x, double y, bool kartesisch)
        +CComplex(double anderes)
        +get_real(short nachkommastellen) double
        +get_imaginaer(short nachkommastellen) double
        +get_betrag(short nachkommastellen) double
        +get_phase(short nachkommastellen) double
        +gradmaß(double bogenmaß) double
        +bogenmaß(double gradmaß) double
        +set_real(double wert) void
        +set_imaginaer(double wert) void
        +set_betrag(double wert) void
        +set_phase(double wert) void
        +toString(bool kartesisch) string
        +operator+=(const CComplex& rechts) CComplex&
        +operator-=(const CComplex& rechts) CComplex&
        +operator*=(const CComplex& rechts) CComplex&
        +operator/=(const CComplex& rechts) CComplex&
        +operator-() CComplex
    }

    CComplexReader "0..1" *-- "0..*" CComplex : speichert

    note for CComplex "Freie friend-Funktionen<br/>Binäre Rechenoperatoren, Vergleiche und Stream-Ausgabe"
```

---

## UML-Klassendiagramm Kontoverwaltung

---

```mermaid
classDiagram
    direction TB

    class CKunde {
        -string nachname
        -string vorname
        -DatumT geburtsdatum
        -short alter
        -validiere_geburtsdatum(DatumT datum) bool
        -berechne_alter() void
        +CKunde(string nachname, DatumT geburtsdatum, string vorname)
        +anzeigen() string
        +get_name() const string&
        +get_vorname() const string&
        +get_alter() const short&
    }

    class CBankkunde {
        -vector~CKonto*~ konten
        -short anzahl_konten
        -short ANZAHL_KONTEN = 5$
        +CBankkunde(string nachname, DatumT geburtsdatum, string vorname)
        +~CBankkunde()
        +get_anzahl_konten() const short&
        +get_gesamtsaldo() double
        +get_kontenliste() void
        +get_konto(CKonto* konto) CKonto&
        +add_konto(CKonto* konto) void
        +delete_konto(CKonto* konto) void
        +delete_all_kontos() void
    }

    class CKonto {
        -unsigned long long kontonummer
        -double kontostand
        -int laufende_nummer$
        -int anzahl_konten$
        -init_kontostand(double kontostand) void
        -set_bankkunde(CBankkunde* bankkunde) void
        #get_anzahl_konten() const int&$
        #set_kontostand(double kontostand, string berechtigung) void
        +CKonto(double kontostand)
        +~CKonto()
        +anzeigen() void
        +zeige_anzahl_konten() void$
        +get_kontostand() const double&
        +get_kontonummer() const unsigned long long&
        +einzahlen(double betrag) void
        +auszahlen(double betrag) double
    }

    class CSparbuch {
        -double zinssatz
        -double bearbeitungsgebuehr$
        +CSparbuch(double kontostand, double zinssatz)
        +get_zinssatz() const double&
        +get_bearbeitungsgebuehr() const double&$
        +set_bearbeitungsgebuehr(double gebuehr) void$
        +verzinsen() void
        +einzahlen(double betrag) void
        +anzeigen() void
    }

    class CGirokonto {
        -double kredit
        +CGirokonto(double kontostand, double kreditrahmen)
        +get_kredit() const double&
        +set_kredit(double kreditrahmen) void
        +auszahlen(double betrag) double
        +anzeigen() void
    }

    CKunde <|-- CBankkunde
    CKonto <|-- CSparbuch
    CKonto <|-- CGirokonto
    CBankkunde "0..1" -- "0..5" CKonto : verwaltet

    note for CKonto "Virtuell: anzeigen(), einzahlen(), auszahlen()<br/>Freie friend-Funktion: zeige_gesamtbetrag()"
```


<div align="center">

[![GitHub](https://img.shields.io/badge/GitHub-24292f?style=for-the-badge)](https://github.com/p-keminer/objektorientierte-programmierung-thga)
[![GitLab](https://img.shields.io/badge/GitLab-24292f?style=for-the-badge)](https://gitlab.thga.de/philip.keminer/OOP)
[![⬆_Nach_oben](https://img.shields.io/badge/⬆_Nach_Oben-24292f?style=for-the-badge)](#top)

</div>
