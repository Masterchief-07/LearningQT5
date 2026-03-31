#include "jsonparser.h"

#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonValue>
#include <QDebug>

bool JsonParser::parse(const QString &jsonString, QString *errorMessage)
{
    m_root = QJsonObject();

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        if (errorMessage) {
            *errorMessage = parseError.errorString();
        }
        return false;
    }

    if (!doc.isObject()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("JSON root is not an object");
        }
        return false;
    }

    m_root = doc.object();
    return true;
}

QString JsonParser::stringValue(const QString &key, const QString &defaultValue) const
{
    const QJsonValue v = m_root.value(key);
    return v.isString() ? v.toString() : defaultValue;
}

int JsonParser::intValue(const QString &key, int defaultValue) const
{
    const QJsonValue v = m_root.value(key);
    if (v.isDouble()) {
        return static_cast<int>(v.toDouble());
    }
    if (v.isString()) {
        bool ok = false;
        const int n = v.toString().toInt(&ok);
        return ok ? n : defaultValue;
    }
    return defaultValue;
}

bool JsonParser::boolValue(const QString &key, bool defaultValue) const
{
    const QJsonValue v = m_root.value(key);
    return v.isBool() ? v.toBool() : defaultValue;
}

QStringList JsonParser::arrayOfStrings(const QString &key) const
{
    QStringList out;
    const QJsonValue v = m_root.value(key);
    if (!v.isArray()) {
        return out;
    }

    const QJsonArray arr = v.toArray();
    for (const QJsonValue &item : arr) {
        if (item.isString()) {
            out.append(item.toString());
        }
    }
    return out;
}

void JsonParser::iterateNumberArray(const QString &key) const
{
    const QJsonValue v = m_root.value(key);
    if (!v.isArray()) {
        qDebug() << "Key" << key << "is not an array";
        return;
    }

    const QJsonArray arr = v.toArray();
    qDebug() << "Iterating numeric array" << key << "count:" << arr.size();
    for (int i = 0; i < arr.size(); ++i) {
        const QJsonValue item = arr.at(i);
        if (item.isDouble()) {
            qDebug() << "  [" << i << "] =" << item.toDouble();
        }
    }
}

QString JsonParser::buildUserJson(const QString &name, int age, const QStringList &tags)
{
    QJsonObject user;
    user[QStringLiteral("name")] = name;
    user[QStringLiteral("age")] = age;

    QJsonArray tagArray;
    for (const QString &t : tags) {
        tagArray.append(t);
    }
    user[QStringLiteral("tags")] = tagArray;

    QJsonObject envelope;
    envelope[QStringLiteral("user")] = user;
    envelope[QStringLiteral("version")] = 1;

    const QJsonDocument doc(envelope);
    return QString::fromUtf8(doc.toJson(QJsonDocument::Indented));
}

QString JsonParser::prettyPrint(const QString &jsonString)
{
    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8(), &err);
    if (err.error != QJsonParseError::NoError) {
        return QStringLiteral("(invalid JSON: %1)").arg(err.errorString());
    }
    return QString::fromUtf8(doc.toJson(QJsonDocument::Indented));
}
