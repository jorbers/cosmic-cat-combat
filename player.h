#ifndef PLAYER_H
#define PLAYER_H

#include <QObject>
#include <QDate>

class Player
{
    QString username;
    QString password;
    int age;
    QString firstName;
    QString lastName;
    QString avatar; //filepath as string
    QDate birthday;
    QVector<double> scoreHistory;


public:
    Player(const QJsonObject& json);
    bool isBirthdayToday ();
    QString getUsername() const; //used in PlayerManager to verify if username is taken
    void addScore (double score);
    QVector<double> getScores ();
    QString getFirstName ();
    QString getLastName ();
    QDate getBirthday();
    QString getAvatar();
    QString getPassword() const;
};


#endif // PLAYER_H
