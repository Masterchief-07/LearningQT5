#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtQml>

#include "contactmodel.h"

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName(QStringLiteral("LearningQt"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("example.local"));
    QCoreApplication::setApplicationName(QStringLiteral("ContactManager"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0"));

    QGuiApplication app(argc, argv);

    qmlRegisterType<ContactModel>("com.example.contacts", 1, 0, "ContactModel");

    QQmlApplicationEngine engine;
    const QUrl mainQml(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated, &app,
                     [mainQml](QObject *obj, const QUrl &objUrl) {
                         if (!obj && mainQml == objUrl)
                             QCoreApplication::exit(-1);
                     },
                     Qt::QueuedConnection);
    engine.load(mainQml);

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
