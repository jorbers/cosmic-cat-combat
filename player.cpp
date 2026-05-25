#include "player.h"
#include <QJsonObject>
#include "PlayerManager.h"

Player::Player(const QJsonObject& json){
    username = json.value("username").toString();
    password = json.value("password").toString();
    age = json.value("age").toInt();
    firstName = json.value("firstName").toString();
    lastName = json.value("lastName").toString();
    avatar = json.value("avatar").toString();

    QString birthdayStr = json.value("birthday").toString();
    birthday = QDate::fromString(birthdayStr, "yyyy-MM-dd");
}

bool Player:: isBirthdayToday(){
    QDate today = QDate::currentDate();
    return today.month() == birthday.month() && today.day() == birthday.day();
}

QString Player::getUsername() const{
    return username;
}

void Player:: addScore(double score){
    scoreHistory.push_back(score);
    double bestScore = PlayerManager::getInstance()->getBestTime();

    if (bestScore ==0 || score < bestScore) {
        PlayerManager::getInstance()->updateBestTime(score);
    }
}

QVector<double> Player::getScores(){
    return scoreHistory;
}

QString Player::getFirstName (){
    return firstName;
}
QString Player:: getLastName (){
    return lastName;
}
QDate Player:: getBirthday(){
    return birthday;
}
QString Player:: getAvatar(){
    return avatar;
}
QString Player::getPassword() const {
    return password;
}
