#include "pew.h"
#include "cat.h"
#include "gameConfig.h"
#include "gamescene.h"
#include "larry.h"
#include <QGraphicsScene>

Pew::Pew(qreal startX, qreal startY, bool fromPopcat)
    : isPopcatPew(fromPopcat)
{
    setPixmap(QPixmap(fromPopcat ? ":/assets/pew2.png" : ":/assets/pew2.png")
                  .scaled(GameConfig::pewWidth,
                          GameConfig::pewHeight,
                          Qt::KeepAspectRatio,
                          Qt::SmoothTransformation));

    setPos(startX, startY);

    moveTimer = new QTimer(this);
    connect(moveTimer, &QTimer::timeout, this, &Pew::moveForward);
    moveTimer->start(GameConfig::pewInterval); // configurable timer speed

}

Pew::~Pew()
{
    stop();
}

void Pew::stop()
{
    if (moveTimer) {
        moveTimer->stop();
    }
}

void Pew::moveForward()
{
    if (!scene()) {
        stop();
        deleteLater();
        return;
    }

    if (GameScene *gs = qobject_cast<GameScene *>(scene())) {
        if (gs->gameOver) {
            stop();
            scene()->removeItem(this);
            deleteLater();
            return;
        }
    }

    moveBy(isPopcatPew ? GameConfig::pewSpeed : -GameConfig::pewSpeed, 0); // move to the right

    if (x() < 0 || x() > scene()->width()) {
        scene()->removeItem(this);
        deleteLater();
        return;
    }

    QList<QGraphicsItem *> collisions = collidingItems();
    for (QGraphicsItem *item : collisions) {
        if (isPopcatPew) {
            Larry *larry = dynamic_cast<Larry *>(item);
            if (larry) {
                larry->hitByPew();
                scene()->removeItem(this);
                deleteLater();
                return;
            }
        } else {
            Cat *cat = dynamic_cast<Cat *>(item);
            if (cat) {
                cat->takeDamage();
                scene()->removeItem(this);
                deleteLater();
                return;
            }
        }
    }

}
