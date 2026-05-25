#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "playermanager.h"
#include "player.h"
#include <QLineEdit>
#include <QPushButton>
#include <QString>


LoginWindow::LoginWindow(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    connect(ui->main_menu_button, &QPushButton::clicked, this, [this]() {emit main_menu_return();});
    connect(ui->login_button, &QPushButton::clicked, this, [this](){attemptLogin();});

}

void LoginWindow::attemptLogin(){
    const QString username = ui->username_line_edit->text().trimmed();
    const QString password = ui->password_line_edit->text();

    //check its filled out
    if (username.isEmpty() || password.isEmpty()) {
        ui->popup_login_msg->setText("Please enter both username and password.");
        return;
    }

    //check valid username
    PlayerManager *pm = PlayerManager::getInstance();
    Player *p = pm->getPlayerByUsername(const_cast<QString&>(username));
    if (!p) {
        ui->popup_login_msg->setText("Username not found.");
        return;
    }

    //check password
    if (p->getPassword() != password) {
        ui->popup_login_msg->setText("Incorrect password.");
        return;
    }

    //if its all valid
    pm->setCurrentPlayer(p);
    emit login_success();
    hide();
}
