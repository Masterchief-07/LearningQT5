#include <QCoreApplication>
#include <QDataStream>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSettings>
#include <QTextStream>
#include <QVector>

struct Student {
    QString name;
    int age = 0;
    double grade = 0.0;
};

static void demoTextStream(const QString &textPath)
{
    qDebug() << "\n--- QTextStream: write then read line by line ---";

    QFile outFile(textPath);
    if (!outFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Write failed:" << outFile.errorString();
        return;
    }

    QTextStream out(&outFile);
    out.setCodec("UTF-8");
    out << "First line of notes" << "\n";
    out << "Second line with number " << 2 << Qt::endl;
    outFile.close();

    QFile inFile(textPath);
    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Read failed:" << inFile.errorString();
        return;
    }

    QTextStream in(&inFile);
    in.setCodec("UTF-8");
    while (!in.atEnd())
        qDebug() << "Line:" << in.readLine();
    inFile.close();
}

static void demoDataStream(const QString &binaryPath)
{
    qDebug() << "\n--- QDataStream: binary list of students ---";

    const QVector<Student> toWrite = {
        {QStringLiteral("Alice"), 20, 91.5},
        {QStringLiteral("Bob"), 19, 88.0},
        {QStringLiteral("Carol"), 21, 95.25},
    };

    QFile outFile(binaryPath);
    if (!outFile.open(QIODevice::WriteOnly)) {
        qWarning() << "Binary write failed:" << outFile.errorString();
        return;
    }

    QDataStream out(&outFile);
    out.setVersion(QDataStream::Qt_5_15);
    out << static_cast<qint32>(toWrite.size());
    for (const Student &s : toWrite)
        out << s.name << s.age << s.grade;
    outFile.close();

    QFile inFile(binaryPath);
    if (!inFile.open(QIODevice::ReadOnly)) {
        qWarning() << "Binary read failed:" << inFile.errorString();
        return;
    }

    QDataStream in(&inFile);
    in.setVersion(QDataStream::Qt_5_15);
    qint32 count = 0;
    in >> count;
    for (qint32 i = 0; i < count; ++i) {
        Student s;
        in >> s.name >> s.age >> s.grade;
        if (in.status() != QDataStream::Ok) {
            qWarning() << "Stream error while reading student" << i;
            break;
        }
        qDebug() << s.name << "age" << s.age << "grade" << s.grade;
    }
    inFile.close();
}

static void demoDirAndFileInfo(const QString &dirPath, const QString &sampleFile)
{
    qDebug() << "\n--- QDir::entryList ---";
    QDir dir(dirPath);
    if (!dir.exists()) {
        qWarning() << "Directory does not exist:" << dirPath;
        return;
    }

    const QStringList entries =
        dir.entryList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    for (const QString &name : entries)
        qDebug() << "Entry:" << name;

    qDebug() << "\n--- QFileInfo metadata ---";
    QFileInfo info(sampleFile);
    if (!info.exists()) {
        qWarning() << "No file at" << sampleFile;
        return;
    }

    qDebug() << "fileName:" << info.fileName();
    qDebug() << "absoluteFilePath:" << info.absoluteFilePath();
    qDebug() << "suffix:" << info.suffix();
    qDebug() << "size:" << info.size();
    qDebug() << "isFile:" << info.isFile() << "isDir:" << info.isDir();
    qDebug() << "created:" << info.created();
    qDebug() << "lastModified:" << info.lastModified();
}

static void demoSettings()
{
    qDebug() << "\n--- QSettings: save and load ---";

    QSettings settings;
    settings.beginGroup("demo");
    settings.setValue("lastRun", QStringLiteral("Chapter 12 example"));
    settings.setValue("counter", settings.value("counter", 0).toInt() + 1);
    settings.endGroup();
    settings.sync();

    settings.beginGroup("demo");
    qDebug() << "lastRun:" << settings.value("lastRun").toString();
    qDebug() << "counter (increments each run):" << settings.value("counter").toInt();
    settings.endGroup();

    const QString iniPath =
        QDir(QDir::tempPath()).filePath(QStringLiteral("qt_ch12_file_operations_portable.ini"));
    {
        QSettings portable(iniPath, QSettings::IniFormat);
        portable.setValue("app/theme", QStringLiteral("dark"));
        portable.sync();
    }
    {
        QSettings portable(iniPath, QSettings::IniFormat);
        qDebug() << "IniFormat portable file:" << iniPath;
        qDebug() << "app/theme:" << portable.value("app/theme", QStringLiteral("light")).toString();
    }
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("QtCourse"));
    QCoreApplication::setApplicationName(QStringLiteral("Ch12FileOperations"));

    const QString base =
        QDir(QDir::tempPath()).filePath(QStringLiteral("qt_ch12_file_operations"));
    if (!QDir().mkpath(base)) {
        qWarning() << "Could not create" << base;
        return 1;
    }

    qDebug() << "Working directory for demo files:" << base;
    qDebug() << "QDir::home():" << QDir::home().absolutePath();
    qDebug() << "QDir::temp():" << QDir::temp().absolutePath();

    const QString textPath = QDir(base).filePath(QStringLiteral("notes.txt"));
    const QString binaryPath = QDir(base).filePath(QStringLiteral("students.bin"));

    demoTextStream(textPath);
    demoDataStream(binaryPath);
    demoDirAndFileInfo(base, textPath);
    demoSettings();

    qDebug() << "\nDone.";
    return 0;
}
