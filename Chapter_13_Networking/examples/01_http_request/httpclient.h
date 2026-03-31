#ifndef HTTPCLIENT_H
#define HTTPCLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QUrl>
#include <QByteArray>

class QNetworkReply;

class HttpClient : public QObject
{
    Q_OBJECT

public:
    explicit HttpClient(QObject *parent = nullptr);

    void doGet(const QUrl &url);
    void doPost(const QUrl &url, const QByteArray &data);

signals:
    void responseReceived(const QString &response);
    void errorOccurred(const QString &error);

private:
    void onReplyFinished(QNetworkReply *reply);

    QNetworkAccessManager m_manager;
};

#endif // HTTPCLIENT_H
