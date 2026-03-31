#ifndef COLORMAKER_H
#define COLORMAKER_H

#include <QColor>
#include <QObject>
#include <QTimer>

class ColorMaker : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QColor currentColor READ currentColor NOTIFY colorChanged)
    Q_PROPERTY(Algorithm algorithm READ algorithm WRITE setAlgorithm NOTIFY algorithmChanged)

public:
    enum Algorithm {
        Random,
        Linear,
        Gradient
    };
    Q_ENUM(Algorithm)

    explicit ColorMaker(QObject *parent = nullptr);

    QColor currentColor() const { return m_color; }
    Algorithm algorithm() const { return m_algorithm; }
    void setAlgorithm(Algorithm value);

    Q_INVOKABLE void generateColor();

signals:
    void colorChanged();
    void algorithmChanged();

private:
    QColor m_color;
    Algorithm m_algorithm;
    QTimer m_timer;
    int m_linearHue;
    int m_gradientT;
};

#endif // COLORMAKER_H
