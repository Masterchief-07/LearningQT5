#include "httpclient.h"

#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

HttpClient::HttpClient(QObject *parent)
    : QObject(parent)
    , m_manager(this)
{
}

void HttpClient::doGet(const QUrl &url)
{
    QNetworkRequest request(url);
    QNetworkReply *reply = m_manager.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onReplyFinished(reply);
    });
}

void HttpClient::doPost(const QUrl &url, const QByteArray &data)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    QNetworkReply *reply = m_manager.post(request, data);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onReplyFinished(reply);
    });
}

void HttpClient::onReplyFinished(QNetworkReply *reply)
{
    if (!reply) {
        return;
    }

    if (reply->error() != QNetworkReply::NoError) {
        const QString message = QStringLiteral("%1: %2")
                                    .arg(reply->error())
                                    .arg(reply->errorString());
        emit errorOccurred(message);
        reply->deleteLater();
        return;
    }

    const QByteArray body = reply->readAll();
    reply->deleteLater();
    emit responseReceived(QString::fromUtf8(body));
}
