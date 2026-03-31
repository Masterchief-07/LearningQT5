#include "colormaker.h"

#include <QRandomGenerator>

ColorMaker::ColorMaker(QObject *parent)
    : QObject(parent)
    , m_color(120, 160, 200)
    , m_algorithm(Random)
    , m_linearHue(0)
    , m_gradientT(0)
{
    m_timer.setInterval(900);
    connect(&m_timer, &QTimer::timeout, this, &ColorMaker::generateColor);
    m_timer.start();
}

void ColorMaker::setAlgorithm(Algorithm value)
{
    if (m_algorithm == value)
        return;
    m_algorithm = value;
    emit algorithmChanged();
}

void ColorMaker::generateColor()
{
    switch (m_algorithm) {
    case Random:
        m_color = QColor::fromRgb(
            QRandomGenerator::global()->bounded(256),
            QRandomGenerator::global()->bounded(256),
            QRandomGenerator::global()->bounded(256));
        break;
    case Linear:
        m_linearHue = (m_linearHue + 18) % 360;
        m_color = QColor::fromHsv(m_linearHue, 210, 235);
        break;
    case Gradient:
        m_gradientT = (m_gradientT + 3) % 100;
        {
            const QColor a(70, 130, 210);
            const QColor b(230, 100, 150);
            const qreal t = m_gradientT / 99.0;
            m_color = QColor::fromRgbF(
                a.redF() + (b.redF() - a.redF()) * t,
                a.greenF() + (b.greenF() - a.greenF()) * t,
                a.blueF() + (b.blueF() - a.blueF()) * t);
        }
        break;
    }
    emit colorChanged();
}
