#include "widerstandsnetzwerke/gui/Messungsfenster.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setStyle(QStringLiteral("Fusion"));

    QFile stylesheet(QStringLiteral(":/assets/netzwerksimulator.qss"));
    if (stylesheet.open(QIODevice::ReadOnly)) {
        app.setStyleSheet(QString::fromUtf8(stylesheet.readAll()));
    }

    Messungsfenster window;
    window.show();
    return app.exec();
}
