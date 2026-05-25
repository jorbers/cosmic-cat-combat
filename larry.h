#ifndef LARRY_H
#define LARRY_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>

class Larry : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT

public:
    Larry();
    ~Larry();
    void startRetreat();
    void hitByPew();            // Called when Larry hit by Pew
    void startAttackMode();     // Starts evil Larry movement
    void shootEnemyPew();
    void stop();

private:
    // Setup
    void setupInitialSprite();
    void setupAudio();
    void setupHealthBar();
    void setupTimers();

    // Timers
    QTimer *peekInTimer = nullptr;            // Peek in from right (sliding to the left)
    QTimer *retreatDecisionTimer = nullptr;   // 1 second pause before retreat (if !hit, retreat)
    QTimer *retreatTimer = nullptr;           // Retreat back to the right (if !hit)
    QTimer *attackMovementTimer = nullptr;    // Used to bounce Larry up and down and advance forward when attacking
    QTimer *enemyFireTimer = nullptr;

    // State-based behavior
    void startPeek();           // Begin peeking onto screen from right side
    void cueEntranceSound();    // Play entrance audio (only once per peek)
    void continuePeek();        // Move left, while entrance music playing
    void onPeekComplete();      // Called after Larry is completely revealed
    void maybeStartRetreat();   // Wait for 1s, retreat off screen if not hit
    void continueRetreat();     // Retreat back to the right (offscreen)
    void relocate();            // Have Larry re-peek from a new position (randomY position)
    void takeDamage();          // Reduce health (update healthBarFg)
    bool canTakeDamage() const;
    void resetForNextPeekCycle();  // Reset state/health after retreating offscreen
    void checkGameOverCondition(); // If Larry reaches Popcat before his health reaches 0

    // Audio
    QMediaPlayer *entrancePlayer;   // Played when peeking
    QAudioOutput *entranceOutput;

    QMediaPlayer *evilVoicePlayer;  // Played when hit (before entering attack mode)
    QAudioOutput *evilVoiceOutput;

    QMediaPlayer *hitSoundPlayer;   // Played when Pew collides with Larry
    QAudioOutput *hitSoundOutput;

    // Health Bar
    QGraphicsRectItem *healthBarBg; // Appears at the start of attack mode
    QGraphicsRectItem *healthBarFg;

    // State Trackers
    bool hasPlayedEntranceSound = false;
    bool hasBeenHit = false;
    bool isInAttackMode = false;
    bool isMonologuing = false;
    bool hasBeenTriggeredByFirstPew = false; // true after first pew starts transition

    int health = 5;
    int maxHealth = 5;
    int movDir = 1;     // Direction for up/down bouncing
    int attackSpeed = 10;

};

#endif // LARRY_H
