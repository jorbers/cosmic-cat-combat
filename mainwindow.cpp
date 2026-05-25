#include "mainwindow.h"
#include "loginwindow.h"
#include "player.h"
#include "setgame.h"
#include "signupwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)

{

    ui.setupUi(this);

    // Connect login button click to signal
    connect(ui.login, &QPushButton::clicked, this, &MainWindow::setLogin);

    // Connect signup button click to signal
    connect(ui.signup, &QPushButton::clicked, this, &MainWindow::setSignUp);

    // Connect play click to signal
    connect(ui.play, &QPushButton::clicked, this, &MainWindow::setGuest);

    connect(ui.exit, &QPushButton::clicked, this, &MainWindow::quitGame);

}

void MainWindow::setSignUp(){
    emit signupClicked();
}
void MainWindow::setLogin(){
    emit loginClicked();

}
void MainWindow::setGuest(){

    emit playClicked();
}
void MainWindow::quitGame(){
    QApplication::quit();

}





