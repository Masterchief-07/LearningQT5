#ifndef WORKER_H
#define WORKER_H

#include <QObject>
#include <QString>

/**
 * Runs heavy work (counting primes up to an upper bound) on a worker thread.
 * Must live on the QThread after moveToThread(); do not touch GUI here.
 */
class Worker : public QObject
{
    Q_OBJECT

public:
    explicit Worker(QObject *parent = nullptr);

    void setUpperBound(int n);

public slots:
    void doWork();

signals:
    void progress(int percent);
    void resultReady(const QString &result);
    void finished();

private:
    static bool isPrime(int p);

    int m_upperBound;
};

#endif // WORKER_H
