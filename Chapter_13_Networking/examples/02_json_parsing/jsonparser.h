#ifndef JSONPARSER_H
#define JSONPARSER_H

#include <QString>
#include <QStringList>
#include <QJsonObject>
#include <QJsonArray>

class JsonParser
{
public:
    JsonParser() = default;

    bool parse(const QString &jsonString, QString *errorMessage = nullptr);

    QString stringValue(const QString &key, const QString &defaultValue = QString()) const;
    int intValue(const QString &key, int defaultValue = 0) const;
    bool boolValue(const QString &key, bool defaultValue = false) const;

    QStringList arrayOfStrings(const QString &key) const;
    void iterateNumberArray(const QString &key) const;

    static QString buildUserJson(const QString &name, int age, const QStringList &tags);
    static QString prettyPrint(const QString &jsonString);

    const QJsonObject &rootObject() const { return m_root; }

private:
    QJsonObject m_root;
};

#endif // JSONPARSER_H
