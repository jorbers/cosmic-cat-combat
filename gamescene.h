#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QMediaPlayer>
#include <QElapsedTimer>

class GameScene : public QGraphicsScene {
    Q_OBJECT

    QMediaPlayer *bgMusicPlayer = nullptr;
    QAudioOutput *bgMusicOutput = nullptr;

public:
    GameScene(QObject *parent = nullptr);
    ~GameScene();

    void startBackgroundMusic();
    void stopBackgroundMusic();
    void cleanupScene();

    void triggerVictoryTransition();
    void triggerDefeatTransition();

    void playAgainScreen();

    void resetGame();

    void startRoundTimer();

    bool larryIsMonologuing = false;
    bool gameOver = false;

signals:
    void mainMenuClicked();
    void replayClicked();
    void returnToScoreboard();

private:
    void showOverlayWithImage(const QString &imagePath);
    void stopGameplayItems();
    void showPostGameActions();

    QGraphicsPixmapItem *transitionOverlay = nullptr;       // The overlay image that fades in
    QGraphicsOpacityEffect *overlayEffect = nullptr;        // Controls the overlay's opacity
    QPropertyAnimation *overlayAnim = nullptr;
    QElapsedTimer *roundTimer = nullptr;        // Animates the fade-in
    bool postGameActionsShown = false;
};

#endif // GAMESCENE_H
