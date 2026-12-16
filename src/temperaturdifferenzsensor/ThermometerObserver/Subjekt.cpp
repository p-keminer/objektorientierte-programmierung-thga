#include "temperaturdifferenzsensor/ThermometerObserver/Subjekt.h"


CSubjekt::CSubjekt(void)
{
}
void CSubjekt::anmelden(CBeobachter * b)
{
	beobachter.push_back(b);

}
void CSubjekt::abmelden(CBeobachter * b)
{
	beobachter.remove(b);
}
void CSubjekt::benachrichtige(void)
{
	list<CBeobachter *>::iterator it;
	for (it = beobachter.begin(); it != beobachter.end(); it++)
	{
		(*it)->aktualisiere();
	}
}
CSubjekt::~CSubjekt(void)
{
}
