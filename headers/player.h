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

    //VIDAS JUGADOR
    int vidas;


    Player();

    void Update(float time);

    void Draw(float time);

    // PERDER VIDA / MUERTE
    void PerderVida();
    bool EstaMuerto();

    Rectangle GetRect() { return player; }
};