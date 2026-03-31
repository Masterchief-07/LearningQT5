#include <QApplication>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QSpinBox>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>

static QPushButton *makeColoredButton(const QString &text, const QString &color)
{
    QPushButton *b = new QPushButton(text);
    b->setStyleSheet(QStringLiteral("background-color: %1; color: white; font-weight: bold; padding: 8px;")
                         .arg(color));
    return b;
}

static QWidget *createHBoxTab()
{
    QWidget *page = new QWidget;
    QHBoxLayout *layout = new QHBoxLayout(page);

    layout->addWidget(makeColoredButton(QStringLiteral("Red"), QStringLiteral("#c0392b")));
    layout->addWidget(makeColoredButton(QStringLiteral("Green"), QStringLiteral("#27ae60")));
    layout->addWidget(makeColoredButton(QStringLiteral("Blue"), QStringLiteral("#2980b9")));
    layout->addStretch(1);
    layout->addWidget(new QPushButton(QStringLiteral("After stretch")));

    return page;
}

static QWidget *createVBoxTab()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->addWidget(new QLabel(QStringLiteral("<b>Vertical layout</b> — labels and fields")));
    layout->addWidget(new QLabel(QStringLiteral("City:")));
    layout->addWidget(new QLineEdit);
    layout->addSpacing(12);
    layout->addWidget(new QLabel(QStringLiteral("Country:")));
    layout->addWidget(new QLineEdit);
    layout->addStretch(1);
    layout->addWidget(new QLabel(QStringLiteral("Spacer above pushed this label down.")));

    return page;
}

static QWidget *createGridTab()
{
    QWidget *page = new QWidget;
    QGridLayout *grid = new QGridLayout(page);

    const QStringList labels = {
        QStringLiteral("7"), QStringLiteral("8"), QStringLiteral("9"),
        QStringLiteral("4"), QStringLiteral("5"), QStringLiteral("6"),
        QStringLiteral("1"), QStringLiteral("2"), QStringLiteral("3"),
    };
    for (int i = 0; i < 9; ++i) {
        const int row = i / 3;
        const int col = i % 3;
        grid->addWidget(new QPushButton(labels.at(i)), row, col);
    }
    grid->addWidget(new QPushButton(QStringLiteral("0")), 3, 0, 1, 3);

    return page;
}

static QWidget *createFormTab()
{
    QWidget *page = new QWidget;
    QFormLayout *form = new QFormLayout(page);

    form->addRow(QStringLiteral("&Name:"), new QLineEdit);
    form->addRow(QStringLiteral("&Email:"), new QLineEdit);
    QSpinBox *age = new QSpinBox;
    age->setRange(0, 120);
    age->setValue(25);
    form->addRow(QStringLiteral("&Age:"), age);

    return page;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("Chapter 05 — Layout types (Qt 5.15)"));
    window.resize(520, 360);

    QTabWidget *tabs = new QTabWidget;
    tabs->addTab(createHBoxTab(), QStringLiteral("QHBoxLayout"));
    tabs->addTab(createVBoxTab(), QStringLiteral("QVBoxLayout"));
    tabs->addTab(createGridTab(), QStringLiteral("QGridLayout"));
    tabs->addTab(createFormTab(), QStringLiteral("QFormLayout"));

    window.setCentralWidget(tabs);
    window.show();

    return app.exec();
}
