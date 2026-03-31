#include <QApplication>
#include "eventwidget.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    EventWidget w;
    w.show();

    return app.exec();
}
