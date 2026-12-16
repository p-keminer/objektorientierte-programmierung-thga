#include "widerstandsnetzwerke/gui/Messungsfenster.h"
#include "widerstandsnetzwerke/gui/Diagramm.h"
#include "widerstandsnetzwerke/bauteile/passiv/Widerstand.h"
#include "widerstandsnetzwerke/schaltungen/Reihenschaltung.h"
#include "widerstandsnetzwerke/bauteile/passiv/Kondensator.h"
#include "widerstandsnetzwerke/bauteile/passiv/Spule.h"
#include "widerstandsnetzwerke/schaltungen/Parallelschaltung.h"

#include <QApplication>
#include <QFile>
#include <iostream>



int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    Messungsfenster window;
    Diagramm &diagramm = window.get_diagramm();

    Widerstand R1(100);
    Widerstand R2(1000);
    Spule L1(0.1);
    Kondensator C1(10e-6);

    Parallelschaltung PS1;
    PS1.hinzufügen(&R2);
    PS1.hinzufügen(&C1);

    Reihenschaltung RS1;
    RS1.hinzufügen(&R1);
    RS1.hinzufügen(&L1);
    RS1.hinzufügen(&PS1);

    auto aktualisiere_messung = [&diagramm, &RS1](double amplitude, double frequenz, double phase,
                             int samplerate, int samples) {
        phase = phase * pi / 180;
        Spannungsquelle quelle(amplitude,frequenz,phase);
        try {
            Messung messung(quelle, RS1, samplerate, samples);
            auto [zeit, spannung, strom ] = messung.sammle_vektoren();
            diagramm.set_messdaten(zeit,spannung, strom);
        } catch (const std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
        }
    };

    QObject::connect(&window,
                     &Messungsfenster::werte_geaendert,
                     &diagramm,
                     aktualisiere_messung);

    window.show();
    window.sende_werte();

    return app.exec();
}
