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
    float superFastSpeed;

    bool slowMode;
    bool superFastMode;

    //VIDAS JUGADOR
    int vidas;
    bool invencible;
    float tiempoInvencible;

    Player();

    void Update(float time);

    void Draw(float time);

    // PERDER VIDA / MUERTE
    void PerderVida();
    bool EstaMuerto();

    Rectangle GetRect() { return player; }
};