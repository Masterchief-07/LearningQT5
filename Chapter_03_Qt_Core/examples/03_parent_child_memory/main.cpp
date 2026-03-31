#include <QCoreApplication>
#include <QDebug>
#include <QObject>

class TrackedObject : public QObject
{
    Q_OBJECT
public:
    explicit TrackedObject(const QString &name, QObject *parent = nullptr)
        : QObject(parent)
    {
        setObjectName(name);
        qDebug() << "  Created:" << objectName();
    }

    ~TrackedObject() override
    {
        qDebug() << "  Destroyed:" << objectName();
    }
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "Creating parent-child hierarchy...";

    // Parent owns all children -- no manual delete needed
    auto *parent = new TrackedObject("Parent");
    auto *child1 = new TrackedObject("Child-1", parent);
    auto *child2 = new TrackedObject("Child-2", parent);
    new TrackedObject("Grandchild-1", child1);
    new TrackedObject("Grandchild-2", child1);

    qDebug() << "\nParent's children:" << parent->children().count();
    qDebug() << "Child-1's children:" << child1->children().count();

    qDebug() << "\nDeleting parent (all children auto-deleted)...";
    delete parent;

    qDebug() << "\nDone. Notice destruction order is bottom-up.";

    return 0;
}

#include "main.moc"
