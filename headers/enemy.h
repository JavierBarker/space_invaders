// ===============================
// enemy.h
// ===============================

#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include <cmath>

class Enemy
{
public:

    Rectangle enemy;

    float targetX;
    float targetY;

    float speed;

    int type;

    bool formationComplete;

    float animOffset;

    float shootTimer;

    Enemy(float x, float y, int enemyType);

    void Update();

    void Draw();
};

#endif