#pragma once

#include <QAbstractListModel>
#include <QString>
#include <QVector>

struct Contact {
    QString name;
    QString phone;
    QString email;
    bool favorite = false;
};

class ContactModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum ContactRoles {
        NameRole = Qt::UserRole + 1,
        PhoneRole,
        EmailRole,
        FavoriteRole
    };
    Q_ENUM(ContactRoles)

    explicit ContactModel(QObject *parent = nullptr);
    ~ContactModel() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void addContact(const QString &name, const QString &phone, const QString &email);
    Q_INVOKABLE void removeContact(int row);
    Q_INVOKABLE void toggleFavorite(int row);

private:
    void loadFromSettings();
    void saveToSettings() const;

    QVector<Contact> m_contacts;
};
