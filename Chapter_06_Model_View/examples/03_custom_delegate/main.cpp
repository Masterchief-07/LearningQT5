#include <QApplication>
#include <QHeaderView>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTableView>

#include "stardelegate.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QStandardItemModel model(0, 3);
    model.setHorizontalHeaderLabels(QStringList()
        << QObject::tr("Title")
        << QObject::tr("Rating (0–5)")
        << QObject::tr("Notes"));

    auto addRow = [&](const QString &title, int rating, const QString &notes) {
        const int row = model.rowCount();
        model.insertRow(row);
        model.setItem(row, 0, new QStandardItem(title));
        auto *ratingItem = new QStandardItem;
        ratingItem->setData(rating, Qt::DisplayRole);
        ratingItem->setData(rating, Qt::EditRole);
        model.setItem(row, 1, ratingItem);
        model.setItem(row, 2, new QStandardItem(notes));
    };

    addRow(QObject::tr("Introduction to Qt"), 5, QObject::tr("Excellent"));
    addRow(QObject::tr("Model/View chapter"), 4, QObject::tr("Challenging but useful"));
    addRow(QObject::tr("Delegates"), 3, QObject::tr("Practice with paint()"));

    QTableView view;
    view.setWindowTitle(QObject::tr("Star delegate — QStyledItemDelegate"));
    view.setModel(&model);
    view.setItemDelegateForColumn(1, new StarDelegate(&view));
    view.horizontalHeader()->setStretchLastSection(true);
    view.resizeColumnsToContents();
    view.resize(640, 200);
    view.show();

    return app.exec();
}
