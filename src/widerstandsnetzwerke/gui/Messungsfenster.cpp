#include "widerstandsnetzwerke/gui/Messungsfenster.h"
#include "ui_Messungsfenster.h"

void Messungsfenster::sende_werte() {
    emit werte_geaendert(ui->spin_amplitude->value(),
                         ui->spin_frequenz->value(),
                         ui->spin_phase->value(),
                         ui->spin_samplingrate->value(),
                         ui->spin_samples->value());
}

void Messungsfenster::init_signals_and_slots() {
    connect(ui->spin_amplitude, &QDoubleSpinBox::valueChanged,
            this, &Messungsfenster::sende_werte);
    connect(ui->spin_frequenz, &QDoubleSpinBox::valueChanged,
            this, &Messungsfenster::sende_werte);
    connect(ui->spin_phase, &QDoubleSpinBox::valueChanged,
            this, &Messungsfenster::sende_werte);
    connect(ui->spin_samplingrate, &QSpinBox::valueChanged,
            this, &Messungsfenster::sende_werte);
    connect(ui->spin_samples, &QSpinBox::valueChanged,
           this, &Messungsfenster::sende_werte);
}

Messungsfenster::Messungsfenster()
    : ui(new Ui::Messungsfenster)
{
    ui->setupUi(this);
    init_signals_and_slots();

}

Messungsfenster::~Messungsfenster() {
    delete ui;
}

Diagramm &Messungsfenster::get_diagramm() {
    return *ui->diagram;
}
