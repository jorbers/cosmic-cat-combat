#ifndef GAMEPAGE_H
#define GAMEPAGE_H

#include "gamescene.h"
#include "player.h"
#include <QWidget>

namespace Ui {
class gamepage;
}

class gamepage : public QWidget
{
    Q_OBJECT

public:
    explicit gamepage(Player *player, QWidget *parent = nullptr);
    GameScene* getScene() const;
    ~gamepage();
    void activate();

signals:
    void replayClicked();

private:
    Ui::gamepage *ui;
    GameScene *scene;
    QGraphicsView *view;
    Player *currentPlayer;
};

#endif // GAMEPAGE_H
