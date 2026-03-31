#ifndef CONTACTMODEL_H
#define CONTACTMODEL_H

#include <QAbstractListModel>
#include <QString>
#include <QVector>

struct Contact {
    QString name;
    QString phone;
    QString email;
};

class ContactModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum ContactRoles {
        NameRole = Qt::UserRole + 1,
        PhoneRole,
        EmailRole
    };

    explicit ContactModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void addContact(const QString &name, const QString &phone, const QString &email);
    Q_INVOKABLE void removeContact(int index);

private:
    QVector<Contact> m_contacts;
};

#endif // CONTACTMODEL_H
