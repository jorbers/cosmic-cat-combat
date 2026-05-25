#ifndef FORMS_H
#define FORMS_H

#include <QWidget>
#include "gamepage.h"
#include "loginwindow.h"
#include "mainwindow.h"
#include "signupwindow.h"
#include "setgame.h"

namespace Ui {
class forms;
}

class forms : public QWidget
{
    Q_OBJECT

public:
    explicit forms(QWidget *parent = nullptr);
    void goToLoginPage();
    void gotToSignUppage();
    void gotToSetGame();
    void goToGame();
    void goToMainMenu();

    ~forms();

private:
    Ui::forms *ui;
    MainWindow *mainwindow;
    LoginWindow *loginwindow;
    SignUpWindow *signupwindow;
    setgame *setGame;
    gamepage *gamePage;
};

#endif // FORMS_H
