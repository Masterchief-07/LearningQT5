#include "contactmodel.h"

#include <QLoggingCategory>
#include <QSettings>

Q_LOGGING_CATEGORY(lcContactModel, "contacts.model")

namespace {
constexpr char kSettingsArrayKey[] = "contacts";
constexpr char kNameKey[] = "name";
constexpr char kPhoneKey[] = "phone";
constexpr char kEmailKey[] = "email";
constexpr char kFavoriteKey[] = "favorite";
} // namespace

ContactModel::ContactModel(QObject *parent)
    : QAbstractListModel(parent)
{
    loadFromSettings();
}

ContactModel::~ContactModel() = default;

void ContactModel::loadFromSettings()
{
    QSettings settings;
    const int n = settings.beginReadArray(kSettingsArrayKey);
    m_contacts.reserve(n);
    for (int i = 0; i < n; ++i) {
        settings.setArrayIndex(i);
        Contact c;
        c.name = settings.value(kNameKey).toString();
        c.phone = settings.value(kPhoneKey).toString();
        c.email = settings.value(kEmailKey).toString();
        c.favorite = settings.value(kFavoriteKey, false).toBool();
        m_contacts.append(c);
    }
    settings.endArray();
    qCDebug(lcContactModel) << "Loaded" << m_contacts.size() << "contacts from QSettings";
}

void ContactModel::saveToSettings() const
{
    QSettings settings;
    settings.beginWriteArray(kSettingsArrayKey);
    for (int i = 0; i < m_contacts.size(); ++i) {
        settings.setArrayIndex(i);
        const Contact &c = m_contacts.at(i);
        settings.setValue(kNameKey, c.name);
        settings.setValue(kPhoneKey, c.phone);
        settings.setValue(kEmailKey, c.email);
        settings.setValue(kFavoriteKey, c.favorite);
    }
    settings.endArray();
    qCDebug(lcContactModel) << "Saved" << m_contacts.size() << "contacts to QSettings";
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
    case FavoriteRole:
        return c.favorite;
    default:
        return QVariant();
    }
}

bool ContactModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_contacts.size())
        return false;

    Contact &c = m_contacts[index.row()];
    if (role == FavoriteRole) {
        const bool fav = value.toBool();
        if (c.favorite == fav)
            return false;
        c.favorite = fav;
        emit dataChanged(index, index, { FavoriteRole });
        saveToSettings();
        return true;
    }
    return false;
}

Qt::ItemFlags ContactModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}

QHash<int, QByteArray> ContactModel::roleNames() const
{
    return {
        { NameRole, QByteArrayLiteral("name") },
        { PhoneRole, QByteArrayLiteral("phone") },
        { EmailRole, QByteArrayLiteral("email") },
        { FavoriteRole, QByteArrayLiteral("favorite") },
    };
}

void ContactModel::addContact(const QString &name, const QString &phone, const QString &email)
{
    const QString trimmedName = name.trimmed();
    if (trimmedName.isEmpty()) {
        qCWarning(lcContactModel) << "addContact ignored: empty name";
        return;
    }

    const int row = m_contacts.size();
    beginInsertRows(QModelIndex(), row, row);
    m_contacts.append({ trimmedName, phone.trimmed(), email.trimmed(), false });
    endInsertRows();
    saveToSettings();
    qCDebug(lcContactModel) << "Added contact at row" << row;
}

void ContactModel::removeContact(int row)
{
    if (row < 0 || row >= m_contacts.size())
        return;

    beginRemoveRows(QModelIndex(), row, row);
    m_contacts.removeAt(row);
    endRemoveRows();
    saveToSettings();
    qCDebug(lcContactModel) << "Removed contact at row" << row;
}

void ContactModel::toggleFavorite(int row)
{
    if (row < 0 || row >= m_contacts.size())
        return;

    QModelIndex idx = index(row, 0);
    const bool next = !m_contacts.at(row).favorite;
    setData(idx, next, FavoriteRole);
}
