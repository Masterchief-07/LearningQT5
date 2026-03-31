#include "person.h"

Person::Person(QObject *parent)
    : QObject(parent)
    , m_age(0)
{
}

QString Person::name() const { return m_name; }

void Person::setName(const QString &name)
{
    if (m_name != name) {
        m_name = name;
        emit nameChanged(m_name);
    }
}

int Person::age() const { return m_age; }

void Person::setAge(int age)
{
    if (m_age != age) {
        m_age = age;
        emit ageChanged(m_age);
    }
}
