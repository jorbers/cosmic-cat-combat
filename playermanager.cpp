#include "PlayerManager.h"
#include <QJsonObject>

PlayerManager::PlayerManager()
    :guestPlayer(QJsonObject{
          {"username", "Guest"},
          {"password", "Guest12345!"},
          {"age", 24},
          {"firstName", "Guest"},
          {"lastName", "Guest"},
          {"avatar", ":/catpics/csi_cat.jpeg"},
          {"birthday", "2000-01-01"}
      })
{
    currentPlayer = &guestPlayer;

}
PlayerManager* PlayerManager::instancePtr = nullptr;


PlayerManager* PlayerManager::getInstance(){
    if (instancePtr == nullptr) {
        instancePtr = new PlayerManager();
    }
    return instancePtr;
}

void PlayerManager:: addPlayer(Player player){
    players.push_back(player);
}


bool PlayerManager:: usernameTaken (const QString& username) const{
    for (const Player& p : players){
        if(p.getUsername() == username){
            return true;
        }
    }
    return false;
}

Player* PlayerManager:: getPlayerByUsername (QString& username){
    for (Player& player : players){
        if (player.getUsername()== username)
            return &player;
    }
    return nullptr; //user not found, should prompt to create new user
}

void PlayerManager:: setCurrentPlayer(Player* player){
    currentPlayer = player;
}

Player* PlayerManager:: getCurrentPlayer() const{
    return currentPlayer;
}

double PlayerManager:: getBestTime(){
    return bestTime;
}


void PlayerManager:: updateBestTime(double time){
    bestTime = time;
}
