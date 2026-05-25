#ifndef PLAYERMANAGER_H
#define PLAYERMANAGER_H

#include "player.h"

class PlayerManager
{
private:
    QVector<Player> players;
    static PlayerManager *instancePtr;
    Player guestPlayer;
    Player* currentPlayer;

    double bestTime =0;

    PlayerManager();

public:
    static PlayerManager *getInstance();
    void addPlayer (Player player);
    bool usernameTaken (const QString& username) const;
    Player* getPlayerByUsername (QString& username);
    void setCurrentPlayer(Player* player);
    Player* getCurrentPlayer() const; //helps track the currently logged-in user
    double getBestTime();
    void updateBestTime(double time);
};

#endif // PLAYERMANAGER_H
