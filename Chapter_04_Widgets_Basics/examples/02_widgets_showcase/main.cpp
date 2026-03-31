#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QGroupBox>
#include <QComboBox>
#include <QSpinBox>
#include <QSlider>
#include <QProgressBar>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Widgets Showcase — Chapter 04");
    window.resize(420, 520);

    auto *rootLayout = new QVBoxLayout(&window);

    rootLayout->addWidget(new QLabel("QLabel — static text", &window));

    auto *lineEdit = new QLineEdit(&window);
    lineEdit->setPlaceholderText("QLineEdit — type here");
    rootLayout->addWidget(lineEdit);

    auto *echoLabel = new QLabel("(line edit text appears here)", &window);
    QObject::connect(lineEdit, &QLineEdit::textChanged, echoLabel, &QLabel::setText);
    rootLayout->addWidget(echoLabel);

    auto *btn = new QPushButton("QPushButton — click me", &window);
    QObject::connect(btn, &QPushButton::clicked, []() {
        qDebug() << "QPushButton clicked";
    });
    rootLayout->addWidget(btn);

    auto *check = new QCheckBox("QCheckBox — toggle", &window);
    QObject::connect(check, &QCheckBox::toggled, [](bool on) {
        qDebug() << "QCheckBox toggled:" << on;
    });
    rootLayout->addWidget(check);

    auto *groupBox = new QGroupBox("QGroupBox + QRadioButton", &window);
    auto *groupLayout = new QVBoxLayout(groupBox);
    auto *radio1 = new QRadioButton("Option A", groupBox);
    auto *radio2 = new QRadioButton("Option B", groupBox);
    radio1->setChecked(true);
    auto *radioGroup = new QButtonGroup(groupBox);
    radioGroup->addButton(radio1);
    radioGroup->addButton(radio2);
    groupLayout->addWidget(radio1);
    groupLayout->addWidget(radio2);
    rootLayout->addWidget(groupBox);

    auto *combo = new QComboBox(&window);
    combo->addItems({"QComboBox — Red", "Green", "Blue"});
    rootLayout->addWidget(combo);

    auto *spin = new QSpinBox(&window);
    spin->setRange(0, 100);
    spin->setValue(50);
    spin->setPrefix("QSpinBox: ");
    rootLayout->addWidget(spin);

    auto *sliderRow = new QHBoxLayout();
    auto *sliderLabel = new QLabel("QSlider → QProgressBar", &window);
    auto *slider = new QSlider(Qt::Horizontal, &window);
    slider->setRange(0, 100);
    slider->setValue(35);
    auto *progress = new QProgressBar(&window);
    progress->setRange(0, 100);
    progress->setValue(slider->value());
    QObject::connect(slider, &QSlider::valueChanged, progress, &QProgressBar::setValue);
    QObject::connect(spin, QOverload<int>::of(&QSpinBox::valueChanged), slider, &QSlider::setValue);
    QObject::connect(slider, &QSlider::valueChanged, spin, &QSpinBox::setValue);
    sliderRow->addWidget(sliderLabel);
    sliderRow->addWidget(slider, 1);
    rootLayout->addLayout(sliderRow);
    rootLayout->addWidget(progress);

    window.show();
    return app.exec();
}
