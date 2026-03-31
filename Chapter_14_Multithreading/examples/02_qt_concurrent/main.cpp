#include <QCoreApplication>
#include <QDebug>
#include <QEventLoop>
#include <QFuture>
#include <QFutureWatcher>
#include <QList>
#include <QtConcurrent>

static qulonglong factorial(int n)
{
    qulonglong f = 1;
    for (int i = 2; i <= n; ++i)
        f *= static_cast<qulonglong>(i);
    return f;
}

static int square(int x)
{
    return x * x;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "=== QtConcurrent::run — factorial(12) (waitForFinished) ===";
    QFuture<qulonglong> factFuture = QtConcurrent::run(factorial, 12);
    factFuture.waitForFinished();
    qDebug() << "factorial(12) =" << factFuture.result();

    qDebug() << "\n=== QFutureWatcher + QtConcurrent::run — factorial(15) ===";
    QEventLoop loop;
    QFutureWatcher<qulonglong> watcher;
    QObject::connect(&watcher, &QFutureWatcher<qulonglong>::finished,
                     &loop, &QEventLoop::quit);
    watcher.setFuture(QtConcurrent::run(factorial, 15));
    loop.exec();
    qDebug() << "factorial(15) =" << watcher.result();

    qDebug() << "\n=== QtConcurrent::mapped — squares in parallel ===";
    const QList<int> inputs = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    QFuture<int> mappedFuture = QtConcurrent::mapped(inputs, square);
    mappedFuture.waitForFinished();
    qDebug() << "inputs:" << inputs;
    QList<int> outputs;
    outputs.reserve(mappedFuture.resultCount());
    for (int i = 0; i < mappedFuture.resultCount(); ++i)
        outputs.append(mappedFuture.resultAt(i));
    qDebug() << "squares:" << outputs;

    return 0;
}
