#include "forms.h"
#include "ui_forms.h"
#include "playermanager.h"


forms::forms(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::forms)
    , mainwindow(nullptr)
    , loginwindow(nullptr)
    , signupwindow(nullptr)
    , setGame(nullptr)
    , gamePage(nullptr)
{
    ui->setupUi(this);

    mainwindow = new MainWindow();
    loginwindow = new LoginWindow();
    signupwindow = new SignUpWindow();

    ui -> stackedWidget -> addWidget(mainwindow);
    ui->stackedWidget->addWidget(signupwindow);
    ui->stackedWidget->addWidget(loginwindow);

    ui->stackedWidget->setCurrentWidget(mainwindow);

    connect(mainwindow, &MainWindow::loginClicked, this, &forms::goToLoginPage);



    connect(mainwindow, &MainWindow::signupClicked, this, &forms::gotToSignUppage);


    connect(mainwindow, &MainWindow::playClicked, this, &forms::gotToSetGame);


    connect(signupwindow, &SignUpWindow::main_menu_return, this, &forms::goToMainMenu);
    connect(signupwindow, &SignUpWindow::valid_signup,this,&forms::goToLoginPage);

    connect(loginwindow, &LoginWindow::main_menu_return,this, &forms::goToMainMenu);
    connect(loginwindow, &LoginWindow::login_success, this, &forms::gotToSetGame);

}

void forms::goToLoginPage(){
    // Set the current page to the login page
    ui->stackedWidget->setCurrentWidget(loginwindow);
}

void forms::gotToSignUppage(){
    // Set the current page to the sign up page
    ui->stackedWidget->setCurrentWidget(signupwindow);
}

void forms::gotToSetGame(){
    if (setGame) {
        ui->stackedWidget->removeWidget(setGame);
        setGame->deleteLater();
        setGame = nullptr;
    }

    Player* current = PlayerManager::getInstance()->getCurrentPlayer();
    setGame = new setgame(current, this);
    ui->stackedWidget->addWidget(setGame);
    connect(setGame, &setgame::playClicked, this, &forms::goToGame);
    // Set the current page to the set game page
    ui->stackedWidget->setCurrentWidget(setGame);
}

void forms::goToGame(){
    if (gamePage) {
        if (GameScene *scene = gamePage->getScene()) {
            scene->cleanupScene();
        }
        ui->stackedWidget->removeWidget(gamePage);
        gamePage->deleteLater();
        gamePage = nullptr;
    }

    Player* current = PlayerManager::getInstance()->getCurrentPlayer();

    gamePage = new gamepage(current, this);
    ui->stackedWidget->addWidget(gamePage);
    ui->stackedWidget->setCurrentWidget(gamePage);
    gamePage->activate();

    connect(gamePage->getScene(), &GameScene::replayClicked, this, &forms::goToGame);
    connect(gamePage->getScene(), &GameScene::mainMenuClicked, this, &forms::goToMainMenu);
    connect(gamePage->getScene(), &GameScene::returnToScoreboard, this, &forms::gotToSetGame);
}


void forms::goToMainMenu(){
    //to back to main menu
    ui->stackedWidget->setCurrentWidget(mainwindow);
}

forms::~forms()
{
    delete ui;
}
