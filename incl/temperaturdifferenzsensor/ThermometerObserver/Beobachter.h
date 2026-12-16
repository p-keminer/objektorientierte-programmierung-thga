#pragma once
// Interfaceklasse CBeobachter (Beobachtermuster)
class CBeobachter
{
public:
// Name: CBeaobachter 
// Aufgabe: Konstruktor 
//Eingabeparameter:
//	- keine
// Ausgabeparameter:
//	- keine
	CBeobachter(void);
// Name: aktualisiere
// Aufgabe: virtuelle Funktion zum aktualisieren der Paramater vom beobachteten Subjekt
//			- muss von der abgeleiteten Klasse implementiert werden
//Eingabeparameter:
//	- keine
// Ausgabeparameter:
//	- keine
	virtual void aktualisiere(void)=0;
// Name: ~CBeobachter
// Aufgabe: virtueller Destruktor
//Eingabeparameter:
//	- keine
// Ausgabeparameter:
//	- keine
	virtual ~CBeobachter(void)=0;
};

