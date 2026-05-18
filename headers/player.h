// ===============================
// headers/player.h
// ===============================

#pragma once

#include "raylib.h"

class Player
{
public:

    Rectangle player;

    float normalSpeed;
    float slowSpeed;

    bool slowMode;

    Player();

    void Update(float time);

    void Draw(float time);
    Rectangle GetRect() { return player; }
};