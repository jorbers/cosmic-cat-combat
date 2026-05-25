#ifndef SIGNUPWINDOW_H
#define SIGNUPWINDOW_H

#include <QWidget>
#include <QJsonObject>
#include <QDate>
#include "playermanager.h"
#include "player.h"
#include "ui_signupwindow.h"

namespace Ui {
class SignUpWindow;
}

class SignUpWindow : public QWidget
{
    Q_OBJECT

public:
    explicit SignUpWindow(QWidget *parent = nullptr);
    ~SignUpWindow();

    void sign_up_request();

signals:
    void main_menu_return();
    void valid_signup();

private:
    Ui::SignUpWindow * ui;
    QString selectedAvatar;

    bool check_unique_username(QString & username); //in player class
    bool check_valid_password(QString & password1,QString &password2); //in player class?

private slots:
    void on_signup_clicked(); // for sign up buttom
    void on_menu_clicked(); //for main menu button


};
#endif // SIGNUPWINDOW_H
