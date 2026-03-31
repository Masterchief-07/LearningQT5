#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

class QCheckBox;
class QLineEdit;

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);

    QString username() const;
    QString password() const;
    bool rememberMe() const;

private:
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QCheckBox *m_rememberCheck;
};

#endif // LOGINDIALOG_H
