#include "setgame.h"
#include "PlayerManager.h"
#include "cat.h"
#include "gameconfig.h"
#include "gamescene.h"
#include "larry.h"
#include "ui_setgame.h"
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QtWidgets/qapplication.h>
#include <QtWidgets/qgraphicsview.h>

setgame::setgame(Player *player, QWidget *parent)
    : QWidget(parent), ui(new Ui::setgame)
{
    ui->setupUi(this);
    currentPlayer = player;
    name = currentPlayer -> getUsername();
    ui->playerName->setText("PLAYER ONE: " + name.toUpper());

    avatar = currentPlayer -> getAvatar();
    ui->playerAvatar->setPixmap(QPixmap(avatar));
    ui->playerAvatar->setScaledContents(true);

    PlayerManager *playerManager = PlayerManager::getInstance();

    // highest score
    double bestTime = playerManager->getBestTime();
    ui->highestScoreLabel->setText(QString::number(bestTime, 'f', 2) + " SEC");

    today = QDate::currentDate();
    QString dateString = today.toString("dddd, MMMM d, yyyy");
    ui->currentDate->setText(dateString.toUpper());

    birthday = currentPlayer -> getBirthday();

    QString message = addBirthdayMessage();
    ui->birthdayMessage->setText(message);

    scoreHistory = currentPlayer -> getScores();
    ui->playerHistory->setColumnCount(2);
    ui->playerHistory->setHorizontalHeaderLabels(QStringList() << "PLAYER" << "SCORE");
    ui->playerHistory->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->playerHistory->verticalHeader()->setDefaultSectionSize(42);
    ui->playerHistory->setRowCount(scoreHistory.isEmpty() ? 1 : scoreHistory.size());

    if (scoreHistory.isEmpty()) {
        QTableWidgetItem *playerItem = new QTableWidgetItem(name.toUpper());
        QTableWidgetItem *scoreItem = new QTableWidgetItem("--.-- SEC");

        playerItem->setTextAlignment(Qt::AlignCenter);
        scoreItem->setTextAlignment(Qt::AlignCenter);

        ui->playerHistory->setItem(0, 0, playerItem);
        ui->playerHistory->setItem(0, 1, scoreItem);
    } else {
        for (int row = 0; row < scoreHistory.size(); ++row) {
            QTableWidgetItem *playerItem = new QTableWidgetItem(name.toUpper());
            QTableWidgetItem *scoreItem = new QTableWidgetItem(QString::number(scoreHistory[row], 'f', 2) + " SEC");

            playerItem->setTextAlignment(Qt::AlignCenter);
            scoreItem->setTextAlignment(Qt::AlignCenter);

            ui->playerHistory->setItem(row, 0, playerItem);
            ui->playerHistory->setItem(row, 1, scoreItem);
        }
    }


    // add connections for play and exit
    connect(ui->play, &QPushButton::clicked, this, &setgame::onPlayClicked);
    connect(ui->exit, &QPushButton::clicked, this, &setgame::quitGame);




}

void setgame::onPlayClicked() {
    // Emit the signal to inform that play was clicked
    emit playClicked();
}

void setgame::quitGame()

{
    QApplication::quit();
}


QString setgame::addBirthdayMessage()
{
    if (currentPlayer->isBirthdayToday()) {
        return "HAPPY BIRTHDAY!";
    }

    else {
        return "";
    }
}

setgame::~setgame()
{
    delete ui;
}
