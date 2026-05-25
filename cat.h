#ifndef CAT_H
#define CAT_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>
#include <QKeyEvent>
#include <QTimer>
#include <QGraphicsScene>


class Cat : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT

public:
    Cat();
    ~Cat();
    void setMouthOpen(bool open);
    void setGameScene(QGraphicsScene *scene);
    void shootPew();
    void takeDamage();
    void stop();

    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    QMediaPlayer *loopedPopPlayer;
    QAudioOutput *loopedPopOutput;
    QMediaPlayer *tapPopPlayer;
    QAudioOutput *tapPopOutput;

    QTimer *mouthAnimTimer;
    QGraphicsScene *gameScene;

    bool mouthOpen = false;
    bool spacePressed = false;

    int health = 3;
    int maxHealth = 3;

    QGraphicsRectItem *healthBarBg;
    QGraphicsRectItem *healthBarFg;

};

#endif // CAT_H
