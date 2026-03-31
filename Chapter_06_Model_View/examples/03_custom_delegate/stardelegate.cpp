#include "stardelegate.h"

#include <QApplication>
#include <QPainter>
#include <QStyle>

StarDelegate::StarDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QString StarDelegate::ratingToStarString(int rating)
{
    rating = qBound(0, rating, MaxStars);
    QString s;
    s.reserve(MaxStars);
    for (int i = 0; i < MaxStars; ++i)
        s += (i < rating) ? QChar(0x2605) : QChar(0x2606); // ★ / ☆
    return s;
}

void StarDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                         const QModelIndex &index) const
{
    const int rating = index.data(Qt::DisplayRole).toInt();
    const QString text = ratingToStarString(rating);

    QStyleOptionViewItem opt = option;
    initStyleOption(&opt, index);
    opt.text.clear();
    opt.icon = QIcon();

    const QWidget *widget = option.widget;
    QStyle *style = widget ? widget->style() : QApplication::style();
    style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);

    painter->save();
    painter->setFont(option.font);
    if (option.state & QStyle::State_Selected)
        painter->setPen(option.palette.color(QPalette::HighlightedText));
    else
        painter->setPen(option.palette.color(QPalette::Text));

    const QRect textRect = style->subElementRect(QStyle::SE_ItemViewItemText, &opt, widget);
    painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, text);
    painter->restore();
}

QSize StarDelegate::sizeHint(const QStyleOptionViewItem &option,
                             const QModelIndex &index) const
{
    QFontMetrics fm(option.font);
    const QString sample = ratingToStarString(MaxStars);
    const QSize textSize = fm.size(0, sample);
    const QSize base = QStyledItemDelegate::sizeHint(option, index);
    return QSize(qMax(base.width(), textSize.width() + 8),
                 qMax(base.height(), textSize.height() + 4));
}
