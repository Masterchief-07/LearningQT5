#ifndef BACKEND_H
#define BACKEND_H

#include <QObject>
#include <QString>

class Backend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString userName READ userName WRITE setUserName NOTIFY userNameChanged)
    Q_PROPERTY(int counter READ counter NOTIFY counterChanged)

public:
    explicit Backend(QObject *parent = nullptr);

    QString userName() const { return m_userName; }
    void setUserName(const QString &name);

    int counter() const { return m_counter; }

    Q_INVOKABLE void incrementCounter();
    Q_INVOKABLE QString getGreeting() const;

signals:
    void userNameChanged();
    void counterChanged();

private:
    QString m_userName;
    int m_counter;
};

#endif // BACKEND_H
