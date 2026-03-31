#include "contactmodel.h"

ContactModel::ContactModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int ContactModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_contacts.size();
}

QVariant ContactModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_contacts.size())
        return QVariant();

    const Contact &c = m_contacts.at(index.row());
    switch (role) {
    case NameRole:
        return c.name;
    case PhoneRole:
        return c.phone;
    case EmailRole:
        return c.email;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> ContactModel::roleNames() const
{
    return {
        { NameRole, "name" },
        { PhoneRole, "phone" },
        { EmailRole, "email" }
    };
}

void ContactModel::addContact(const QString &name, const QString &phone, const QString &email)
{
    const int row = m_contacts.size();
    beginInsertRows(QModelIndex(), row, row);
    m_contacts.append({ name, phone, email });
    endInsertRows();
}

void ContactModel::removeContact(int index)
{
    if (index < 0 || index >= m_contacts.size())
        return;

    beginRemoveRows(QModelIndex(), index, index);
    m_contacts.removeAt(index);
    endRemoveRows();
}
