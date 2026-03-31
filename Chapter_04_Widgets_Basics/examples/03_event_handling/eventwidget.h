#ifndef EVENTWIDGET_H
#define EVENTWIDGET_H

#include <QWidget>

class QMouseEvent;
class QKeyEvent;
class QPaintEvent;
class QCloseEvent;

class EventWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EventWidget(QWidget *parent = nullptr);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
};

#endif // EVENTWIDGET_H
