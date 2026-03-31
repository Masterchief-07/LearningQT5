#include <QCoreApplication>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

#include "httpclient.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    HttpClient client;

    // After GET succeeds, run POST once; then quit the event loop.
    bool getCompleted = false;

    QObject::connect(&client, &HttpClient::responseReceived,
                     [&](const QString &response) {
                         if (!getCompleted) {
                             getCompleted = true;
                             qDebug() << "=== GET response ===";
                             qDebug().noquote() << response;

                             QJsonObject post;
                             post[QStringLiteral("title")] = QStringLiteral("Qt 5.15 Networking");
                             post[QStringLiteral("body")] = QStringLiteral("Posted from Chapter 13 example.");
                             post[QStringLiteral("userId")] = 1;

                             const QByteArray json =
                                 QJsonDocument(post).toJson(QJsonDocument::Compact);

                             qDebug() << "\n=== Sending POST ===";
                             client.doPost(QUrl(QStringLiteral("https://jsonplaceholder.typicode.com/posts")),
                                           json);
                         } else {
                             qDebug() << "\n=== POST response ===";
                             qDebug().noquote() << response;
                             QCoreApplication::quit();
                         }
                     });

    QObject::connect(&client, &HttpClient::errorOccurred, [&](const QString &error) {
        qWarning() << "HTTP error:" << error;
        QCoreApplication::quit();
    });

    qDebug() << "=== GET https://jsonplaceholder.typicode.com/posts/1 ===";
    client.doGet(QUrl(QStringLiteral("https://jsonplaceholder.typicode.com/posts/1")));

    return app.exec();
}
