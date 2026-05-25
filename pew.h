#ifndef PEW_H
#define PEW_H

#include <QGraphicsPixmapItem>
#include <QTimer>

class Pew : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    Pew(qreal startX, qreal startY, bool fromPopcat = true);
    ~Pew();
    void stop();

private slots:
    void moveForward();

private:
    QTimer *moveTimer = nullptr;
    bool isPopcatPew = true;
};

#endif // PEW_H
