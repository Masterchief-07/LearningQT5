#include <QCoreApplication>
#include <QDebug>
#include "mylib.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    qDebug() << MyLib::greet("Student");
    qDebug() << "2 + 3 =" << MyLib::add(2, 3);

    return 0;
}
