#ifndef GAMECONFIG_H
#define GAMECONFIG_H

namespace GameConfig
{

    const int sceneWidth = 1200;
    const int sceneHeight = 800;

    const int popcatWidth = 100;
    const int popcatHeight = 100;
    const int popcatMoveStep = 40;
    const int popcatOpenCloseAnimSpeed = 150;  // ms between open/close
    const int popcatPewOffsetX = GameConfig::popcatWidth / 2;
    const int popcatPewOffsetY = GameConfig::popcatHeight / 3;

    const int larryWidth = 150;
    const int larryHeight = 150;


    const int pewWidth = 40;
    const int pewHeight = 40;

    const int pewSpeed = 10;         // pixels per move
    const int pewInterval = 20;      // ms between moves


}

#endif // GAMECONFIG_H
