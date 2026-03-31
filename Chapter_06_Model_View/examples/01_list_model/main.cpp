#include <QApplication>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QInputDialog>
#include <QListView>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include "todomodel.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle(QObject::tr("Todo List — QAbstractListModel"));

    auto *model = new TodoModel(&window);
    model->addItem(QObject::tr("Learn Qt model/view"));
    model->addItem(QObject::tr("Subclass QAbstractListModel"));
    model->addItem(QObject::tr("Try a custom delegate"));

    auto *view = new QListView;
    view->setModel(model);
    view->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);

    auto *addBtn = new QPushButton(QObject::tr("Add…"));
    auto *removeBtn = new QPushButton(QObject::tr("Remove selected"));

    QObject::connect(addBtn, &QPushButton::clicked, [&]() {
        bool ok = false;
        const QString text = QInputDialog::getText(&window, QObject::tr("New todo"),
            QObject::tr("Description:"), QLineEdit::Normal, QString(), &ok);
        if (ok && !text.trimmed().isEmpty())
            model->addItem(text.trimmed());
    });

    QObject::connect(removeBtn, &QPushButton::clicked, [&]() {
        const QModelIndex current = view->currentIndex();
        if (!current.isValid()) {
            QMessageBox::information(&window, QObject::tr("Remove"),
                QObject::tr("Select a row to remove."));
            return;
        }
        model->removeItem(current.row());
    });

    auto *btnRow = new QHBoxLayout;
    btnRow->addWidget(addBtn);
    btnRow->addWidget(removeBtn);
    btnRow->addStretch();

    auto *mainLay = new QVBoxLayout(&window);
    mainLay->addWidget(view);
    mainLay->addLayout(btnRow);

    window.resize(420, 320);
    window.show();

    return app.exec();
}
