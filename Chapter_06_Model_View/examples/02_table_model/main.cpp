#include <QApplication>
#include <QHeaderView>
#include <QTableView>
#include <QVector>

#include "studentmodel.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QVector<Student> sample;
    sample.append({QStringLiteral("Ada Lovelace"), 36, QStringLiteral("A")});
    sample.append({QStringLiteral("Alan Turing"), 41, QStringLiteral("A+")});
    sample.append({QStringLiteral("Grace Hopper"), 85, QStringLiteral("A")});
    sample.append({QStringLiteral("Edsger Dijkstra"), 72, QStringLiteral("B+")});

    StudentModel model;
    model.setStudents(sample);

    QTableView view;
    view.setWindowTitle(QObject::tr("Students — QAbstractTableModel"));
    view.setModel(&model);
    view.horizontalHeader()->setStretchLastSection(true);
    view.resizeColumnsToContents();
    view.resize(520, 240);
    view.show();

    return app.exec();
}
