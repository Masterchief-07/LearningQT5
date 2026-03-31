#include "backend.h"

Backend::Backend(QObject *parent)
    : QObject(parent)
    , m_userName(QStringLiteral("Qt Learner"))
    , m_counter(0)
{
}

void Backend::setUserName(const QString &name)
{
    if (m_userName == name)
        return;
    m_userName = name;
    emit userNameChanged();
}

void Backend::incrementCounter()
{
    ++m_counter;
    emit counterChanged();
}

QString Backend::getGreeting() const
{
    return tr("Hello, %1! Counter is %2.")
        .arg(m_userName)
        .arg(m_counter);
}
