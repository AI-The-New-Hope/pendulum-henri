#include "pendulumwidget.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    PendulumWidget widget;
    widget.show();

    return app.exec();
}
