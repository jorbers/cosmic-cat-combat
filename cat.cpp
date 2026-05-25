#include "cat.h"
#include "pew.h"
#include "gameConfig.h"
#include "gamescene.h"
#include <QPixmap>
#include <QKeyEvent>
#include <QGraphicsScene>
#include <QMediaDevices>
#include <QAudioDevice>

void Cat::shootPew()
{
    if (gameScene) {
        if (GameScene *gs = qobject_cast<GameScene *>(gameScene)) {
            if (gs->gameOver) return;
        }

        Pew *pew = new Pew(
            x() + GameConfig::popcatPewOffsetX,
            y() + GameConfig::popcatPewOffsetY
        );
        gameScene->addItem(pew);
    }
}

Cat::Cat()
{
    setPixmap(QPixmap(":/assets/cat_closed.png")
                  .scaled(GameConfig::popcatWidth,
                          GameConfig::popcatWidth,
                          Qt::KeepAspectRatio));
    setFlag(QGraphicsItem::ItemIsFocusable);
    setFocus();

    healthBarBg = new QGraphicsRectItem(0, 0, GameConfig::popcatWidth, 8, this);
    healthBarBg->setBrush(Qt::darkGray);
    healthBarBg->setPos(0, -12);

    healthBarFg = new QGraphicsRectItem(0, 0, GameConfig::popcatWidth, 8, this);
    healthBarFg->setBrush(Qt::green);
    healthBarFg->setPos(0, -12);


    mouthOpen = false;
    spacePressed = false;

    // Set up looping sound
    loopedPopPlayer = new QMediaPlayer(this);
    loopedPopOutput = new QAudioOutput(this);
    loopedPopPlayer->setAudioOutput(loopedPopOutput);
    loopedPopPlayer->setSource(QUrl("qrc:/assets/pop3.wav"));
    loopedPopPlayer->setLoops(QMediaPlayer::Infinite);
    loopedPopOutput->setVolume(10.0);
    loopedPopOutput->setDevice(QMediaDevices::defaultAudioOutput());

    tapPopPlayer = new QMediaPlayer(this);
    tapPopOutput = new QAudioOutput(this);
    tapPopPlayer->setAudioOutput(tapPopOutput);
    tapPopPlayer->setSource(QUrl("qrc:/assets/pop_tap.wav"));
    tapPopOutput->setVolume(0.1);
    tapPopOutput->setDevice(QMediaDevices::defaultAudioOutput());

    // Animate mouth and pews
    mouthAnimTimer = new QTimer(this);
    connect(mouthAnimTimer, &QTimer::timeout, this, [=]() {

        mouthOpen = !mouthOpen;     // open/close mouth
        setMouthOpen(mouthOpen);    // update cat image

        if (mouthOpen) {
            shootPew();             // only pew is mouth is set open
        }
    });
}

Cat::~Cat()
{
    stop();
}

void Cat::stop()
{
    spacePressed = false;
    mouthOpen = false;
    gameScene = nullptr;

    if (mouthAnimTimer) {
        mouthAnimTimer->stop();
    }
    if (loopedPopPlayer) {
        loopedPopPlayer->stop();
    }
    if (tapPopPlayer) {
        tapPopPlayer->stop();
    }
}

void Cat::keyPressEvent(QKeyEvent *event)
{
    if (!scene()) return;

    if (event->key() == Qt::Key_Up && y() > 0) {
        setPos(x(), y() - GameConfig::popcatMoveStep);
    } else if (event->key() == Qt::Key_Down
               && y() + boundingRect().height() < scene()->height()) {
        setPos(x(), y() + GameConfig::popcatMoveStep);
    }

    // check if mouthAnimTimer not started (e.g., when spacebar is pressed down)
    if (event->key() == Qt::Key_Space && !spacePressed) {
        spacePressed = true;
        mouthOpen = true;
        setMouthOpen(true);

        tapPopPlayer->stop();     // reset if playing
        tapPopPlayer->setPosition(0);  // force rewind
        tapPopPlayer->play();     // instant sound for taps
        loopedPopPlayer->play();  // Start looping sound
        loopedPopPlayer->setPosition(0);
        loopedPopPlayer->play();

        shootPew();               // shoot first pew
        mouthAnimTimer->start(GameConfig::popcatOpenCloseAnimSpeed); // start timer, open+close mouth every 150ms
    }
}

void Cat::keyReleaseEvent(QKeyEvent *event)
{
    if (!scene()) return;

    if (event->key() == Qt::Key_Space) {
        spacePressed = false;
        mouthAnimTimer->stop(); // stop open/close animation
        loopedPopPlayer->stop();
        setMouthOpen(false);
    }
}

void Cat::setMouthOpen(bool open)
{
    mouthOpen = open;
    setPixmap(QPixmap(open ? ":/assets/cat_open.png" : ":/assets/cat_closed.png")
                  .scaled(GameConfig::popcatWidth,
                          GameConfig::popcatWidth,
                          Qt::KeepAspectRatio,
                          Qt::SmoothTransformation));
}

void Cat::takeDamage()
{
    if (GameScene *gs = qobject_cast<GameScene *>(scene())) {
        if (gs->gameOver) return;
    }

    health--;

    qDebug() << "[POP] Popcat took damage. HP left:" << health;

    qreal ratio = static_cast<qreal>(health) / maxHealth;
    healthBarFg->setRect(0, 0, GameConfig::popcatWidth * ratio, 8);

    if (health <= 0) {
        qDebug() << "[POP] Popcat is defeated!";
        if (GameScene *gs = qobject_cast<GameScene *>(scene())) {
            gs->stopBackgroundMusic();
            gs->triggerDefeatTransition();
        }
    }
}


void Cat::setGameScene(QGraphicsScene *scene)
{
    gameScene = scene;
}
