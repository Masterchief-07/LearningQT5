#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtQml>

#include "contactmodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qmlRegisterType<ContactModel>("com.example.contacts", 1, 0, "ContactModel");

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
