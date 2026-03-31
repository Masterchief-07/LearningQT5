#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QThread>
#include <QVBoxLayout>
#include <QWidget>

#include "worker.h"

class MainWindow : public QWidget
{
public:
    explicit MainWindow(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setWindowTitle(QStringLiteral("Worker thread — Chapter 14"));

        m_startButton = new QPushButton(QStringLiteral("Start (primes up to 200000)"));
        m_progressBar = new QProgressBar;
        m_progressBar->setRange(0, 100);
        m_progressBar->setValue(0);

        m_resultLabel = new QLabel(QStringLiteral("Result: —"));
        m_resultLabel->setWordWrap(true);

        auto *layout = new QVBoxLayout(this);
        layout->addWidget(m_startButton);
        layout->addWidget(m_progressBar);
        layout->addWidget(m_resultLabel);

        connect(m_startButton, &QPushButton::clicked, this, [this]() { startWork(); });
    }

private:
    void startWork()
    {
        if (m_thread)
            return;

        m_startButton->setEnabled(false);
        m_progressBar->setValue(0);
        m_resultLabel->setText(QStringLiteral("Working…"));

        m_thread = new QThread(this);
        Worker *worker = new Worker;
        worker->setUpperBound(200000);
        worker->moveToThread(m_thread);

        connect(m_thread, &QThread::started, worker, &Worker::doWork);
        connect(worker, &Worker::progress, m_progressBar, &QProgressBar::setValue);
        connect(worker, &Worker::resultReady, this, [this](const QString &result) {
            m_resultLabel->setText(QStringLiteral("Result: %1").arg(result));
        });
        connect(worker, &Worker::finished, m_thread, &QThread::quit);
        connect(worker, &Worker::finished, worker, &QObject::deleteLater);
        connect(m_thread, &QThread::finished, m_thread, &QObject::deleteLater);
        connect(m_thread, &QThread::finished, this, [this]() { onThreadFinished(); });

        m_thread->start();
    }

    void onThreadFinished()
    {
        m_thread = nullptr;
        m_startButton->setEnabled(true);
    }

    QPushButton *m_startButton = nullptr;
    QProgressBar *m_progressBar = nullptr;
    QLabel *m_resultLabel = nullptr;
    QThread *m_thread = nullptr;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow w;
    w.resize(480, 160);
    w.show();

    return app.exec();
}
