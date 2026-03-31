#ifndef MYLIB_H
#define MYLIB_H

#include "mylib_global.h"
#include <QString>

class MYLIB_EXPORT MyLib
{
public:
    static QString greet(const QString &name);
    static int add(int a, int b);
};

#endif // MYLIB_H
