#include <QCoreApplication>
#include <QDebug>

#include "jsonparser.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QString sampleJson = QStringLiteral(
        R"({
    "id": 42,
    "title": "Learn Qt Networking",
    "active": true,
    "scores": [ 10, 20, 30 ],
    "keywords": [ "qt", "json", "http" ]
})");

    qDebug() << "=== Sample JSON (hardcoded) ===";
    qDebug().noquote() << sampleJson;

    JsonParser parser;
    QString parseError;
    if (!parser.parse(sampleJson, &parseError)) {
        qWarning() << "Parse failed:" << parseError;
        return 1;
    }

    qDebug() << "\n=== Extracted fields ===";
    qDebug() << "id (int):" << parser.intValue(QStringLiteral("id"));
    qDebug() << "title (string):" << parser.stringValue(QStringLiteral("title"));
    qDebug() << "active (bool):" << parser.boolValue(QStringLiteral("active"));

    qDebug() << "keywords (string array):" << parser.arrayOfStrings(QStringLiteral("keywords"));

    qDebug() << "\n=== Iterate scores array ===";
    parser.iterateNumberArray(QStringLiteral("scores"));

    qDebug() << "\n=== Build new JSON from scratch ===";
    const QString built = JsonParser::buildUserJson(QStringLiteral("Ada"), 28,
                                                    QStringList{QStringLiteral("cpp"), QStringLiteral("qml")});
    qDebug().noquote() << built;

    qDebug() << "\n=== Re-parse built JSON and show pretty-print ===";
    qDebug().noquote() << JsonParser::prettyPrint(built);

    return 0;
}
