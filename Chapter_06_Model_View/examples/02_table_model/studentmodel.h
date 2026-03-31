#ifndef STUDENTMODEL_H
#define STUDENTMODEL_H

#include <QAbstractTableModel>
#include <QString>
#include <QVector>

struct Student {
    QString name;
    int age = 0;
    QString grade;
};

class StudentModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit StudentModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void setStudents(const QVector<Student> &students);
    const QVector<Student> &students() const { return m_students; }

private:
    QVector<Student> m_students;
};

#endif // STUDENTMODEL_H
