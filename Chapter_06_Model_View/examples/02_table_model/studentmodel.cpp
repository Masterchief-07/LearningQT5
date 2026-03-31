#include "studentmodel.h"

StudentModel::StudentModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int StudentModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_students.size();
}

int StudentModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return 3;
}

QVariant StudentModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_students.size())
        return QVariant();

    if (role != Qt::DisplayRole && role != Qt::EditRole)
        return QVariant();

    const Student &s = m_students.at(index.row());
    switch (index.column()) {
    case 0:
        return s.name;
    case 1:
        return s.age;
    case 2:
        return s.grade;
    default:
        return QVariant();
    }
}

QVariant StudentModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal) {
        switch (section) {
        case 0:
            return tr("Name");
        case 1:
            return tr("Age");
        case 2:
            return tr("Grade");
        default:
            return QVariant();
        }
    }

    return section + 1;
}

void StudentModel::setStudents(const QVector<Student> &students)
{
    beginResetModel();
    m_students = students;
    endResetModel();
}
