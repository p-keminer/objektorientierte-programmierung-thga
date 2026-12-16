#pragma once
#include <list>
using namespace std;
#include "temperaturdifferenzsensor/ThermometerObserver/Beobachter.h"
class CSubjekt
{
private:
		list<CBeobachter *> beobachter;
public:
// Name: CSubjekt
// Aufgabe: Konstruktor
//Eingabeparameter:
//	- keine
// Ausgabeparameter:
//	- keine
	CSubjekt(void);
// Name: registriere
// Aufgabe: Beobachter k�nnen sich bei diesem Subjekt registrieren
//			- Eintrag in der Beobachterliste wird angelegt
//Eingabeparameter:
//	- beobachter: Zu registrierendes Objekt vom Typ CBeobachter
// Ausgabeparameter:
//	- keine
	void anmelden(CBeobachter * beobachter);
// Name: entferne
// Aufgabe: Entfernt �bergebenen Beobachter aus der Liste, falls dieser eingetragen ist.
//Eingabeparameter:
//	- beobachter: Zu entfernendes Objekt vom Typ CBeobachter
// Ausgabeparameter:
//	- keine
	void abmelden(CBeobachter * beobachter);
// Name: benachrichtige
// Aufgabe: Teilt allen Beobachtern in der Liste mit, dass sich der Zustand des Subjektes ge�ndert hat
//Eingabeparameter:
//	- keine
// Ausgabeparameter:
//	- keine
	void benachrichtige(void);
// Name: ~CSubjekt
// Aufgabe: Destruktor
//Eingabeparameter:
//	- keine
// Ausgabeparameter:
//	- keine
	~CSubjekt(void);
};

