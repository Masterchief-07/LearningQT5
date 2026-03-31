#include "logindialog.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("Custom dialog demo — Chapter 05"));
    window.resize(400, 120);

    QWidget *central = new QWidget;
    QHBoxLayout *lay = new QHBoxLayout(central);
    QPushButton *openBtn = new QPushButton(QStringLiteral("Open login dialog…"));
    QLabel *hint = new QLabel(
        QStringLiteral("Click the button to open a modal LoginDialog."));
    hint->setWordWrap(true);
    lay->addWidget(openBtn);
    lay->addWidget(hint, 1);

    QObject::connect(openBtn, &QPushButton::clicked, [&window]() {
        LoginDialog dlg(&window);
        if (dlg.exec() == QDialog::Accepted) {
            const QString summary =
                QStringLiteral("Accepted.\n\nUsername: %1\nRemember me: %2\n\n"
                               "(Password omitted in message.)")
                    .arg(dlg.username())
                    .arg(dlg.rememberMe() ? QStringLiteral("yes") : QStringLiteral("no"));
            QMessageBox::information(&window, QStringLiteral("Login"), summary);
        } else {
            QMessageBox::information(
                &window,
                QStringLiteral("Login"),
                QStringLiteral("Dialog was cancelled or rejected."));
        }
    });

    window.setCentralWidget(central);
    window.show();

    return app.exec();
}
