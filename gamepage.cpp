#include "gamepage.h"
#include "cat.h"
#include "gameconfig.h"
#include "larry.h"
#include "player.h"
#include "ui_gamepage.h"
#include <QtWidgets/qboxlayout.h>
#include <QtWidgets/qgraphicsview.h>

gamepage::gamepage(Player *player, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::gamepage)
{
    ui->setupUi(this);
    currentPlayer = player;

    // Create scene
    scene = new GameScene();

    // Create view to show scene
    view = new QGraphicsView(scene);
    view->setSceneRect(0, 0, GameConfig::sceneWidth, GameConfig::sceneHeight);


    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy  (Qt::ScrollBarAlwaysOff);

    view->setFixedSize(GameConfig::sceneWidth, GameConfig::sceneHeight);


    // Create and add the cat
    Cat *cat = new Cat();
    cat->setPos(20, GameConfig::sceneHeight / 2 - GameConfig::popcatHeight / 2);
    scene->addItem(cat);
    cat->setGameScene(scene);        // ← lets Cat add pews to scene
    cat->setFocus();                  // ← gives Cat keyboard focus


    Larry *larry = new Larry();
    scene->addItem(larry);

    //add it to layout to display
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    setLayout(layout);

}

GameScene* gamepage::getScene() const {
    return scene;
}

gamepage::~gamepage()
{
    if (view) {
        view->setScene(nullptr);
    }
    if (scene) {
        scene->cleanupScene();
        delete scene;
        scene = nullptr;
    }
    delete ui;
}

void gamepage::activate(){
    view->setFocus();
}
