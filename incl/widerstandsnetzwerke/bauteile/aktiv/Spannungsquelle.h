#ifndef OOP_HAUSAUFGABE_SPANNUNGSQUELLE_H
#define OOP_HAUSAUFGABE_SPANNUNGSQUELLE_H

#include <string>

#include "widerstandsnetzwerke/bauteile/Bauteil.h"


using std::string;


class Spannungsquelle {
private:
    double amplitude;
    double frequenz;
    double phase;

    void validiere_nan_inf(double attribut);
public:
    Spannungsquelle(double amplitude, double frequenz, double phase)
        : amplitude(0), frequenz(0), phase(0)
    {
        set_amplitude(amplitude);
        set_frequenz(frequenz);
        set_phase(phase);
    }

    void set_amplitude(double amplitude);
    void set_frequenz(double frequenz);
    void set_phase(double phase);

    double get_amplitude() const {
        return amplitude;
    }

    double get_effektivwert() const;

    double get_frequenz() const {
        return frequenz;
    }

    double get_phase() const {
        return phase;
    }

    double get_spannung(double t) const;


    string to_string() const ;
};


#endif //OOP_HAUSAUFGABE_SPANNUNGSQUELLE_H
