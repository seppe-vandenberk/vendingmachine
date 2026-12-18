#include "GeluidDemoVenster.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    GeluidDemoVenster venster;
    venster.show();
    return app.exec();
}
