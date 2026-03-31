#include <QCoreApplication>
#include <QDebug>
#include "mathutils.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    qDebug() << "Factorial of 5:" << MathUtils::factorial(5);
    qDebug() << "Area of circle (r=3):" << MathUtils::circleArea(3.0);

    return 0;
}
