#include "eventwidget.h"
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPaintEvent>
#include <QCloseEvent>
#include <QPainter>
#include <QMessageBox>
#include <QDebug>

EventWidget::EventWidget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("EventWidget — Chapter 04");
    resize(480, 360);
    setFocusPolicy(Qt::StrongFocus);
}

void EventWidget::mousePressEvent(QMouseEvent *event)
{
    qDebug() << "mousePressEvent at" << event->pos()
             << "button:" << event->button();
    QWidget::mousePressEvent(event);
}

void EventWidget::keyPressEvent(QKeyEvent *event)
{
    qDebug() << "keyPressEvent key:" << event->key()
             << "text:" << event->text();
    QWidget::keyPressEvent(event);
}

void EventWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), palette().window());
    const QRect r(40, 40, width() - 80, height() - 80);
    painter.setBrush(QColor(70, 130, 180));
    painter.setPen(Qt::darkBlue);
    painter.drawRect(r);
    painter.setPen(Qt::white);
    painter.drawText(r, Qt::AlignCenter,
                     tr("Click / keys — see console\nTry closing the window"));
}

void EventWidget::closeEvent(QCloseEvent *event)
{
    const QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        tr("Close"),
        tr("Do you really want to close?"),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (answer == QMessageBox::Yes)
        event->accept();
    else
        event->ignore();
}
