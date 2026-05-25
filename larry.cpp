#include "larry.h"
#include "Pew.h"
#include "GameConfig.h"
#include "gamescene.h"

#include <QRandomGenerator>
#include <QPixmap>
#include <QKeyEvent>
#include <QGraphicsScene>
#include <QMediaDevices>
#include <QAudioDevice>
#include <QTimer>

Larry::Larry()
{

    setupInitialSprite();
    setupAudio();
    setupHealthBar();
    setupTimers();
    startPeek();
}

Larry::~Larry()
{
    stop();
}

void Larry::stop()
{
    if (peekInTimer) peekInTimer->stop();
    if (retreatDecisionTimer) retreatDecisionTimer->stop();
    if (retreatTimer) retreatTimer->stop();
    if (attackMovementTimer) attackMovementTimer->stop();
    if (enemyFireTimer) enemyFireTimer->stop();

    if (entrancePlayer) entrancePlayer->stop();
    if (evilVoicePlayer) evilVoicePlayer->stop();
    if (hitSoundPlayer) hitSoundPlayer->stop();
}

// ~~~~ Initialization ~~~~
void Larry::setupInitialSprite()
{
    setPixmap(QPixmap(":/assets/larry.png")
                  .scaled(GameConfig::larryWidth,
                          GameConfig::larryHeight,
                          Qt::KeepAspectRatio));

    setPos(
        GameConfig::sceneWidth,
        GameConfig::sceneHeight / 2 - GameConfig::larryHeight / 2);

}

void Larry::setupAudio()
{

    entrancePlayer = new QMediaPlayer(this);
    entranceOutput = new QAudioOutput(this);
    entrancePlayer->setAudioOutput(entranceOutput);
    entrancePlayer->setSource(QUrl("qrc:/assets/heres_larry.wav"));
    entranceOutput->setVolume(0.5);
    entranceOutput->setDevice(QMediaDevices::defaultAudioOutput());

    // Setup evil voice (optional)
    evilVoicePlayer = new QMediaPlayer(this);
    evilVoiceOutput = new QAudioOutput(this);
    evilVoicePlayer->setAudioOutput(evilVoiceOutput);
    evilVoicePlayer->setSource(QUrl("qrc:/assets/its_evil_larry.wav")); // make sure this exists!
    evilVoiceOutput->setVolume(1.0);
    evilVoiceOutput->setDevice(QMediaDevices::defaultAudioOutput());

    // Hit sound
    hitSoundPlayer = new QMediaPlayer(this);
    hitSoundOutput = new QAudioOutput(this);
    hitSoundPlayer->setAudioOutput(hitSoundOutput);
    hitSoundPlayer->setSource(QUrl("qrc:/assets/punch.wav"));
    hitSoundOutput->setVolume(2.0);
    hitSoundOutput->setDevice(QMediaDevices::defaultAudioOutput());

}

void Larry::setupHealthBar()
{

    // Health bar
    healthBarBg = new QGraphicsRectItem(0, 0, GameConfig::larryWidth, 8, this);
    healthBarBg->setBrush(Qt::darkGray);
    healthBarBg->setPos(0, -12);
    healthBarBg->setVisible(false);  // <-- hide initially

    healthBarFg = new QGraphicsRectItem(0, 0, GameConfig::larryWidth, 8, this);
    healthBarFg->setBrush(Qt::red);
    healthBarFg->setPos(0, -12);
    healthBarFg->setVisible(false);  // <-- hide initially

}

void Larry::setupTimers()
{
    peekInTimer = new QTimer(this);
    connect(peekInTimer, &QTimer::timeout, this, &Larry::continuePeek);

    retreatDecisionTimer = new QTimer(this);
    retreatDecisionTimer->setSingleShot(true);
    connect(retreatDecisionTimer, &QTimer::timeout, this, &Larry::maybeStartRetreat);

    retreatTimer = new QTimer(this);
    connect(retreatTimer, &QTimer::timeout, this, &Larry::continueRetreat);
}

// ~~~~ Peek Cycle ~~~~
void Larry::startPeek()
{
    peekInTimer->start(60);
}

void Larry::continuePeek()
{
    if (!scene()) return;

    cueEntranceSound();
    if (x() <= GameConfig::sceneWidth - GameConfig::larryWidth / 2) {
        peekInTimer->stop();
        onPeekComplete();
        return;
    }
    moveBy(-1, 0);
}

void Larry::onPeekComplete()
{
    if (!hasBeenHit) {
        retreatDecisionTimer->start(1000);
    }
}

void Larry::maybeStartRetreat()
{
    if (scene() && !hasBeenHit) {
        retreatTimer->start(60);
    }
}

void Larry::continueRetreat()
{
    if (!scene()) return;

    if (x() >= GameConfig::sceneWidth) {
        retreatTimer->stop();
        entrancePlayer->stop();
        relocate();
        resetForNextPeekCycle();
        startPeek();
        return;
    }
    moveBy(1, 0);
}

void Larry::relocate()
{
    int randomY = QRandomGenerator::global()->bounded(
        0, GameConfig::sceneHeight - GameConfig::larryHeight);
    setPos(GameConfig::sceneWidth, randomY);
}

void Larry::resetForNextPeekCycle()
{
    hasPlayedEntranceSound = false;
    hasBeenHit = false;
    isInAttackMode = false;
    // health = maxHealth;
}

// ~~~~ Reactions ~~~~
void Larry::cueEntranceSound()
{
    if (!hasPlayedEntranceSound) {
        entrancePlayer->stop();
        entrancePlayer->setPosition(0);
        entrancePlayer->play();
        hasPlayedEntranceSound = true;
    }
}

bool Larry::canTakeDamage() const {
    return isInAttackMode && !isMonologuing;
}


void Larry::hitByPew()
{
    // Case 1: Larry already triggered & can now take damage
    if (hasBeenTriggeredByFirstPew) {
        if (canTakeDamage()) {
            takeDamage();  // Only if monologue is done
        }
        return; // Always return after processing post-trigger logic
    }

    // Case 2: First time hit!
    hasBeenTriggeredByFirstPew = true;
    isInAttackMode = true;
    isMonologuing = true;

    stop();
    // Snap Larry fully visible on screen
    setPos(GameConfig::sceneWidth - GameConfig::larryWidth * 2 + 20, y() - 70);

    // Swap to evil image
    setPixmap(QPixmap(":/assets/evil_larry.png")
                  .scaled(GameConfig::larryWidth * 2,
                          GameConfig::larryHeight * 2,
                          Qt::KeepAspectRatio,
                          Qt::SmoothTransformation));

    entrancePlayer->stop();
    evilVoicePlayer->stop();
    evilVoicePlayer->setPosition(0);
    evilVoicePlayer->play();

    connect(evilVoicePlayer, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            isMonologuing = false;
            isInAttackMode = true;
            if (scene()) {
                startAttackMode();
            }
            qDebug() << "[LARRY] Monologue done! Starting attack mode.";
        }
    });
}

void Larry::takeDamage()
{
    health--;

    if (health <= 0) {
        hitSoundPlayer->stop();
        hitSoundPlayer->setPosition(0);
        hitSoundPlayer->play();

        if (attackMovementTimer && attackMovementTimer->isActive())
            attackMovementTimer->stop();
        if (enemyFireTimer && enemyFireTimer->isActive())
            enemyFireTimer->stop();

        healthBarBg->setVisible(false);
        healthBarFg->setVisible(false);

        if (GameScene *gs = qobject_cast<GameScene *>(scene())) {
            gs->triggerVictoryTransition();
        }
        return;
    }

    // Play hit sound
    hitSoundPlayer->stop();
    hitSoundPlayer->setPosition(0);
    hitSoundPlayer->play();

    qDebug() << "[LARRY] DAMAGED! HP left:" << health;

    // Shrink slightly with each hit
    int newWidth = boundingRect().width() * 0.9;
    int newHeight = boundingRect().height() * 0.9;

    setPixmap(QPixmap(":/assets/larry.png")
                  .scaled(newWidth, newHeight,
                          Qt::KeepAspectRatio, Qt::SmoothTransformation));

    // Update health bar
    qreal ratio = static_cast<qreal>(health) / maxHealth;
    healthBarFg->setRect(0, 0, GameConfig::larryWidth * ratio, 8);
}

// ~~~~ Attack Mode ~~~~

void Larry::startAttackMode()
{
    if (!scene()) return;

    healthBarFg->setVisible(true);
    healthBarBg->setVisible(true);

    if (GameScene *gs = qobject_cast<GameScene *>(scene())) {
        gs->startBackgroundMusic();
        gs->startRoundTimer();
    }

    if (!enemyFireTimer) {
        enemyFireTimer = new QTimer(this);
        connect(enemyFireTimer, &QTimer::timeout, this, &Larry::shootEnemyPew);
    }
    enemyFireTimer->start(1000);  // fire every second

    if (!attackMovementTimer) {
        attackMovementTimer = new QTimer(this);
        connect(attackMovementTimer, &QTimer::timeout, this, [=]() {
            if (!scene()) return;

            qreal nextY = y() + movDir * attackSpeed;

            // Bounce off top/bottom
            if (nextY <= 0 || nextY + boundingRect().height() >= GameConfig::sceneHeight) {
                movDir *= -1;
                attackSpeed = std::min(attackSpeed + 1, 50);  // speed cap to avoid chaos

                // Move toward Popcat each time he bounces
                qreal nextX = x() - GameConfig::larryWidth / 5;
                if (nextX < 0) nextX = 0;
                setX(nextX);

                checkGameOverCondition();
            }

            setY(nextY);
        });
    }
    attackMovementTimer->start(30);
}

void Larry::shootEnemyPew() {
    if (!scene()) return;

    if (GameScene *gs = qobject_cast<GameScene *>(scene())) {
        if (gs->gameOver) return;
    }
    Pew *pew = new Pew(x(), y() + boundingRect().height() / 2, false); // false = enemy
    scene()->addItem(pew);
}


void Larry::checkGameOverCondition()
{
    if (!scene()) return;

    // If Larry reaches Popcat's side of the screen
    if (x() <= 50) {
        qDebug() << "[LARRY] REACHED POPCAT! Game Over Triggered!";
        if (attackMovementTimer && attackMovementTimer->isActive())
            attackMovementTimer->stop();

        if (GameScene *gameScene = qobject_cast<GameScene *>(scene())) {
            gameScene->triggerDefeatTransition();
        }
    }
}
