// ===============================
// player.cpp
// ===============================

#include "./headers/player.h"
#include "./headers/assets.h"

Player::Player()
{
    player.width = 80;
    player.height = 40;

    player.x = GetScreenWidth() / 2 - player.width / 2;
    player.y = GetScreenHeight() - 120;

    normalSpeed = 5.0f;
    slowSpeed = 2.0f;

    slowMode = false;

    // Vidas iniciales del jugador
    vidas = 3;
}

void Player::Update(float time)
{
    int cycle = (int)time % 23;

    if (cycle >= 15)
    {
        slowMode = true;
    }
    else
    {
        slowMode = false;
    }

    float currentSpeed;

    if (slowMode)
    {
        currentSpeed = slowSpeed;
    }
    else
    {
        currentSpeed = normalSpeed;
    }

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    {
        player.x -= currentSpeed;
    }

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    {
        player.x += currentSpeed;
    }

    int margenIzquierdo = 350;
    int margenDerecho = 350;

    if (player.x < margenIzquierdo)
        player.x = margenIzquierdo;

    if (player.x + player.width > GetScreenWidth() - margenDerecho)
        player.x = GetScreenWidth() - margenDerecho - player.width;
}

void Player::Draw(float time)
{
    int margenIzquierdo = 350;
    int margenDerecho = 350;

    DrawLine(
        margenIzquierdo,
        0,
        margenIzquierdo,
        GetScreenHeight(),
        ORANGE
    );

    DrawLine(
        GetScreenWidth() - margenDerecho,
        0,
        GetScreenWidth() - margenDerecho,
        GetScreenHeight(),
        ORANGE
    );

    // DrawRectangleRec(player, BLUE);

    DrawTexturePro(
        texturaNave,
        { 0, 0, (float)texturaNave.width, (float)texturaNave.height },
        player,
        { 0, 0 },
        0.0f,
        WHITE
    );

    int cycle = (int)time % 23;

    int remaining;

    if (slowMode)
    {
        remaining = 23 - cycle;
    }
    else
    {
        remaining = 15 - cycle;
    }

    int xTexto = GetScreenWidth() - 180;

    DrawText(
        TextFormat("Tiempo: %.0f s", time),
        xTexto,
        40,
        20,
        PURPLE
    );

    if (slowMode)
    {
        DrawText(
            TextFormat("Lento: %d s", remaining),
            xTexto,
            65,
            20,
            RED
        );

        DrawText(
            "MODO LENTO",
            10,
            40,
            30,
            RED
        );
    }
    else
    {
        DrawText(
            TextFormat("Normal: %d s", remaining),
            xTexto,
            65,
            20,
            DARKGREEN
        );

        DrawText(
            "VELOCIDAD NORMAL",
            10,
            40,
            30,
            DARKGREEN
        );
    }

    // Mostrar vidas del jugador
    DrawText(
        TextFormat("Vidas: %i", vidas),
        10,
        80,
        30,
        RED
    );
}

// ===============================
// Función para perder vidas
// ===============================

void Player::PerderVida()
{
    vidas--;
}

// ===============================
// Verificar si el jugador murió
// ===============================

bool Player::EstaMuerto()
{
    return vidas <= 0;
}