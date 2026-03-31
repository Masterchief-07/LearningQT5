#include "mylib.h"

QString MyLib::greet(const QString &name)
{
    return QString("Hello, %1! Greetings from MyLib.").arg(name);
}

int MyLib::add(int a, int b)
{
    return a + b;
}
