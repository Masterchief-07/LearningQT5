#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QTextEdit;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void newFile();
    void openFile();
    void about();

private:
    void createActions();
    void createMenus();
    void createToolBar();
    void createStatusBar();

    QTextEdit *m_textEdit;
    QLabel    *m_statusLabel;
};

#endif // MAINWINDOW_H
