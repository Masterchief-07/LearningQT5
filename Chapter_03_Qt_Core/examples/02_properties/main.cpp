#include <QCoreApplication>
#include <QDebug>
#include "person.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    Person person;

    QObject::connect(&person, &Person::nameChanged, [](const QString &name) {
        qDebug() << "Name changed to:" << name;
    });
    QObject::connect(&person, &Person::ageChanged, [](int age) {
        qDebug() << "Age changed to:" << age;
    });

    person.setName("Alice");
    person.setAge(30);

    qDebug() << "\nReading properties via Q_PROPERTY introspection:";
    qDebug() << "  name:" << person.property("name").toString();
    qDebug() << "  age:" << person.property("age").toInt();

    // Dynamic property (not declared in class)
    person.setProperty("email", "alice@example.com");
    qDebug() << "  email (dynamic):" << person.property("email").toString();

    return 0;
}
