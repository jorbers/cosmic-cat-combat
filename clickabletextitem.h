#ifndef CLICKABLETEXTITEM_H
#define CLICKABLETEXTITEM_H

#include <QGraphicsTextItem>
#include <QObject>

class ClickableTextItem : public QGraphicsTextItem {
    Q_OBJECT
public:
    ClickableTextItem(const QString &text) : QGraphicsTextItem(text) {}

signals:
    void clicked();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override {
        emit clicked();
        QGraphicsTextItem::mousePressEvent(event); // optional
    }
};

#endif // CLICKABLETEXTITEM_H
