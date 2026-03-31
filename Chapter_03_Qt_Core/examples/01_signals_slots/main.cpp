#include <QCoreApplication>
#include <QDebug>
#include "counter.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    Counter counterA;
    Counter counterB;

    // New-style connect: when counterA changes, counterB receives the value
    QObject::connect(&counterA, &Counter::valueChanged,
                     &counterB, &Counter::setValue);

    // Lambda connection: log every change
    QObject::connect(&counterA, &Counter::valueChanged, [](int newValue) {
        qDebug() << "  [Lambda] counterA changed to:" << newValue;
    });

    qDebug() << "Setting counterA to 12...";
    counterA.setValue(12);
    qDebug() << "counterB value:" << counterB.value();

    qDebug() << "Setting counterA to 48...";
    counterA.setValue(48);
    qDebug() << "counterB value:" << counterB.value();

    // Setting same value should NOT emit signal
    qDebug() << "Setting counterA to 48 again (no signal expected)...";
    counterA.setValue(48);
    qDebug() << "counterB value:" << counterB.value();

    return 0;
}
