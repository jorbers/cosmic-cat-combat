#ifndef SETGAME_H
#define SETGAME_H

#include <QWidget>
#include "player.h"
#include "ui_setgame.h"
#include <QDate>

namespace Ui {
class setgame;
}

class setgame : public QWidget
{
    Q_OBJECT

public:

    explicit setgame(Player *player, QWidget *parent = nullptr);
    void quitGame();
    void onPlayClicked();
    void playGame(Player *currentPlayer);
    QString addBirthdayMessage();
    ~setgame();

signals:
    void playClicked();
private:
    Ui::setgame *ui;
    Player *currentPlayer;
    QString name;
    QString avatar;
    QDate today;
    QDate birthday;
    QVector<double> scoreHistory;
    QString highestScore;

};

#endif // SETGAME_H
