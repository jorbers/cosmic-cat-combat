#include "larry.h"
#include "gamescene.h"
#include "GameConfig.h"
#include "Cat.h"
#include "ClickableTextItem.h"
#include "Pew.h"
#include "PlayerManager.h"
#include <QBrush>
#include <QImage>
#include <QPixmap>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QDebug>
#include <QCursor>
#include <QGraphicsSceneMouseEvent>
#include <QApplication>
#include <QTimer>

GameScene::GameScene(QObject *parent)
    : QGraphicsScene(parent)
{
    setSceneRect(0, 0, GameConfig::sceneWidth, GameConfig::sceneHeight);

    // Initial background brush (behind everything)
    setBackgroundBrush(QBrush(QPixmap(":/assets/background.png")
                                  .scaled(GameConfig::sceneWidth,
                                          GameConfig::sceneHeight,
                                          Qt::IgnoreAspectRatio,
                                          Qt::SmoothTransformation)));
}

GameScene::~GameScene()
{
    cleanupScene();
}

void GameScene::triggerVictoryTransition()
{
    if (gameOver) return;
    gameOver = true;

    if (roundTimer && roundTimer->isValid()) {
        double elapsedSec = roundTimer->elapsed() / 1000.00;
        qDebug() << "[ROUND] Player won in" << elapsedSec << "seconds";
        PlayerManager* pm = PlayerManager::getInstance(
            );
        Player* currentPlayer = pm->getCurrentPlayer();
        if (currentPlayer) {
            currentPlayer->addScore(elapsedSec);
        }

        double best = pm->getBestTime();

        if (elapsedSec < best){
            pm->updateBestTime(elapsedSec);
        }
    }

    stopBackgroundMusic();
    stopGameplayItems();

    qDebug() << "[GameScene] triggerVictoryTransition()";
    showOverlayWithImage(":/assets/sweet_victory.png");

    QMediaPlayer *victorySound = new QMediaPlayer(this);
    QAudioOutput *victoryOutput = new QAudioOutput(this);
    victorySound->setAudioOutput(victoryOutput);
    victoryOutput->setVolume(0.5);
    victorySound->setSource(QUrl("qrc:/assets/victory.wav"));
    victorySound->play();

    connect(victorySound, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            showPostGameActions();
        }
    });

}

void GameScene::startBackgroundMusic()
{

    if (!bgMusicPlayer) {
        // Background music (during attack mode)
        bgMusicPlayer = new QMediaPlayer(this);
        bgMusicOutput = new QAudioOutput(this);
        bgMusicPlayer->setAudioOutput(bgMusicOutput);
        bgMusicPlayer->setSource(QUrl("qrc:/assets/bgmusic.wav"));
        bgMusicPlayer->setLoops(QMediaPlayer::Infinite);
        bgMusicOutput->setVolume(2.0);
    }
    bgMusicPlayer->play();

}

void GameScene::stopBackgroundMusic()
{
    if (bgMusicPlayer) {
        bgMusicPlayer->stop();
    }
}

void GameScene::triggerDefeatTransition()
{
    if (gameOver) return;
    gameOver = true;
    stopBackgroundMusic();
    stopGameplayItems();

    qDebug() << "[GameScene] triggerDefeatTransition()";
    showOverlayWithImage(":/assets/cateyes.png");

    QMediaPlayer *defeatSound = new QMediaPlayer(this);
    QAudioOutput *defeatOutput = new QAudioOutput(this);
    defeatSound->setAudioOutput(defeatOutput);
    defeatOutput->setVolume(1.0);
    defeatSound->setSource(QUrl("qrc:/assets/defeat.wav"));
    defeatSound->play();

    connect(defeatSound, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            showPostGameActions();
        }
    });
}

void GameScene::playAgainScreen()
{
    showPostGameActions();
}

void GameScene::showPostGameActions()
{
    if (postGameActionsShown) return;
    postGameActionsShown = true;

    ClickableTextItem *label = new ClickableTextItem("Play Again");
    addItem(label);
    label->setDefaultTextColor(Qt::white);
    label->setFont(QFont("Arial", 24, QFont::Bold));
    label->setZValue(1000);
    label->setPos(width()/2 - 80, height()/2);

    label->setFlag(QGraphicsItem::ItemIsSelectable);
    label->setFlag(QGraphicsItem::ItemIsFocusable);
    label->setCursor(Qt::PointingHandCursor);

    label->setAcceptedMouseButtons(Qt::LeftButton);
    label->setFlag(QGraphicsItem::ItemIsSelectable);

    connect(label, &ClickableTextItem::clicked, this, [=]() {
            qDebug() << "[UI] Play Again clicked!";
            QTimer::singleShot(0, this, [this]() { emit replayClicked(); });
        });

    auto *menuLabel = new ClickableTextItem("Main Menu");
    addItem(menuLabel);
    menuLabel->setDefaultTextColor(Qt::white);
    menuLabel->setFont(QFont("Arial", 24, QFont::Bold));
    menuLabel->setZValue(1000);
    // just 40px below the Play Again
    menuLabel->setPos(sceneRect().width()/2 - 75, sceneRect().height()/2 + 40);

    menuLabel->setAcceptedMouseButtons(Qt::LeftButton);
    menuLabel->setCursor(Qt::PointingHandCursor);

    connect(menuLabel, &ClickableTextItem::clicked, this, [=]() {
        QTimer::singleShot(0, this, [this]() { emit mainMenuClicked(); });
    });

    ClickableTextItem *backLabel = new ClickableTextItem("Scoreboard");
    addItem(backLabel);
    backLabel->setDefaultTextColor(Qt::white);
    backLabel->setFont(QFont("Arial", 24, QFont::Bold));
    backLabel->setZValue(1000);
    backLabel->setPos(width()/2 - 80, height()/2 + 80);
    backLabel->setAcceptedMouseButtons(Qt::LeftButton);
    backLabel->setCursor(Qt::PointingHandCursor);

    //back to score board
    connect(backLabel, &ClickableTextItem::clicked, this, [=]() {
        QTimer::singleShot(0, this, [this]() { emit returnToScoreboard(); });
    });

}

void GameScene::resetGame() {
    qDebug() << "[GameScene] Game is resetting now!";

    cleanupScene();
    gameOver = false;
    larryIsMonologuing = false;
}

void GameScene::cleanupScene()
{
    gameOver = true;
    stopBackgroundMusic();
    stopGameplayItems();

    for (QMediaPlayer *player : findChildren<QMediaPlayer *>()) {
        disconnect(player, nullptr, this, nullptr);
        player->stop();
    }

    if (overlayAnim) {
        overlayAnim->stop();
        delete overlayAnim;
        overlayAnim = nullptr;
    }

    clear();

    transitionOverlay = nullptr;
    overlayEffect = nullptr;
    postGameActionsShown = false;

    if (roundTimer) {
        delete roundTimer;
        roundTimer = nullptr;
    }
}

void GameScene::stopGameplayItems()
{
    for (QGraphicsItem *item : items()) {
        if (Pew *pew = dynamic_cast<Pew *>(item)) {
            pew->stop();
        } else if (Larry *larry = dynamic_cast<Larry *>(item)) {
            larry->stop();
        } else if (Cat *cat = dynamic_cast<Cat *>(item)) {
            cat->stop();
        }
    }
}

void GameScene::showOverlayWithImage(const QString &imagePath)
{
    if (!transitionOverlay) {
        transitionOverlay = addPixmap(QPixmap());
        overlayEffect = new QGraphicsOpacityEffect();
        transitionOverlay->setGraphicsEffect(overlayEffect);
        transitionOverlay->setZValue(999);  // On top of all gameplay elements
        overlayAnim = new QPropertyAnimation(overlayEffect, "opacity", this);
        overlayAnim->setDuration(1000);  // 1 second fade
    }

    transitionOverlay->setPixmap(QPixmap(imagePath)
                                     .scaled(GameConfig::sceneWidth,
                                             GameConfig::sceneHeight,
                                             Qt::IgnoreAspectRatio,
                                             Qt::SmoothTransformation));

    overlayEffect->setOpacity(0.0);
    overlayAnim->stop();
    overlayAnim->setStartValue(0.0);
    overlayAnim->setEndValue(1.0);
    overlayAnim->start();
}

void GameScene::startRoundTimer()
{
    if (!roundTimer)
        roundTimer = new QElapsedTimer();
    roundTimer->start();
}
