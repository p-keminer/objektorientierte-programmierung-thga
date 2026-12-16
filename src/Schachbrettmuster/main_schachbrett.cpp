#include "Schachbrettmuster/Schachbrett.h"


#include <QApplication>





int main(int argc, char* argv[] ) {
    QApplication app(argc, argv);

    Schachbrett brett;



    brett.show();
    return app.exec();
}