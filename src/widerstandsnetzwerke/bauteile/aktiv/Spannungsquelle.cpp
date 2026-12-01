#include "widerstandsnetzwerke/bauteile/aktiv/Spannungsquelle.h"

#include <sstream>
#include <stdexcept>
#include <cmath>
#include <numbers>

using std::ostringstream;
using std::invalid_argument;
using std::isfinite, std::isnan;
using std::sin, std::abs;
using std::numbers::pi;
using std::remainder;

void Spannungsquelle::validiere_nan_inf(double attribut) {
    if (!isfinite(attribut)) throw invalid_argument("Keine Unenedlichen Attribute erlaubt!");
}

void Spannungsquelle::set_amplitude(double amplitude) {
    validiere_nan_inf(amplitude);
    this->amplitude = abs(amplitude);
}

void Spannungsquelle::set_frequenz(double frequenz) {
    if (frequenz < 0) throw invalid_argument("Keine negativen Frequenzen erlaubt!");
    validiere_nan_inf(frequenz);
    this->frequenz = frequenz;
}

void Spannungsquelle::set_phase(double phase) {
    validiere_nan_inf(phase);
    this->phase = remainder(phase, 2*pi);
}

double Spannungsquelle::get_effektivwert() const {
    if (!frequenz) return amplitude;
    return amplitude / sqrt(2);
}

double Spannungsquelle::get_spannung(double t) const {
    if (!frequenz) return amplitude;
    return amplitude * std::sin(2*pi*frequenz*t + phase);
}


string Spannungsquelle::to_string() const {
    ostringstream stream;
    stream << "Amplitude: " << amplitude
           << " Frequenz: " << frequenz
           << " Phase: " << phase;
    return stream.str();
}
