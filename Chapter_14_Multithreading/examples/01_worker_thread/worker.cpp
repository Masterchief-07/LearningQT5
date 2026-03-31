#include "worker.h"

Worker::Worker(QObject *parent)
    : QObject(parent)
    , m_upperBound(100000)
{
}

void Worker::setUpperBound(int n)
{
    m_upperBound = (n < 2) ? 2 : n;
}

bool Worker::isPrime(int p)
{
    if (p < 2)
        return false;
    if (p == 2)
        return true;
    if (p % 2 == 0)
        return false;
    for (int i = 3; i * i <= p; i += 2) {
        if (p % i == 0)
            return false;
    }
    return true;
}

void Worker::doWork()
{
    const int n = m_upperBound;
    int count = 0;
    int lastPercent = -1;

    for (int i = 2; i <= n; ++i) {
        if (isPrime(i))
            ++count;

        const int percent = (i * 100) / n;
        if (percent != lastPercent) {
            lastPercent = percent;
            emit progress(percent);
        }
    }

    const QString summary =
        QStringLiteral("Primes up to %1: %2").arg(n).arg(count);
    emit resultReady(summary);
    emit finished();
}
