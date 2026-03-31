#include "counter.h"

Counter::Counter(QObject *parent)
    : QObject(parent)
    , m_value(0)
{
}

int Counter::value() const
{
    return m_value;
}

void Counter::setValue(int newValue)
{
    if (newValue != m_value) {
        m_value = newValue;
        emit valueChanged(newValue);
    }
}
