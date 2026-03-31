#include <QDebug>
#include <QFile>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTextStream>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // C++: embedded files are opened like normal paths using the ":/" scheme.
    QFile messageFile(QStringLiteral(":/data/message.txt"));
    if (!messageFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open resource:" << messageFile.errorString();
        return -1;
    }

    QTextStream stream(&messageFile);
    stream.setCodec("UTF-8");
    const QString embeddedText = stream.readAll();
    messageFile.close();

    qDebug() << "C++ read :/data/message.txt:";
    qDebug().noquote() << embeddedText;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(
        QStringLiteral("embeddedMessageCpp"),
        embeddedText);

    const QUrl mainQml(QStringLiteral("qrc:/main.qml"));
    engine.load(mainQml);

    if (engine.rootObjects().isEmpty()) {
        qWarning() << "Failed to load" << mainQml;
        return -1;
    }

    return app.exec();
}
