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
    superFastSpeed = 9.0f;

    slowMode = false;
    superFastMode = false; 

    // Vidas iniciales del jugador
    vidas = 3;
}

void Player::Update(float time)
{
    //TIEMPOS DEL CICLO
    const int slowTime =  8;
    const int normalTime = 23;
    const int totalCycle = 30;

    int cycle = (int)time % totalCycle;

    slowMode = false;
    superFastMode = false;

    if (cycle < slowTime)
    {
    slowMode = true;
    }

    else if (cycle < normalTime)
    {
        //velocidad normal
    }

else
{ 
    superFastMode = true;
}

    float currentSpeed;

    if (superFastMode)
    currentSpeed = superFastSpeed;
    else if (slowMode)
    currentSpeed = slowSpeed;
    else
    currentSpeed = normalSpeed;

    //movimiento izquierda

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        player.x -= currentSpeed;
    
 
    //Movimiento derecha
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        player.x += currentSpeed;
    

    //limites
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

   // TIEMPOS DEL CICLO

    const int slowTime = 8;
    const int normalTime = 23;
    const int totalCycle = 30;

    int cycle = (int)time % totalCycle;

    int remaining;

    if (cycle < slowTime)
    {
        remaining = slowTime - cycle;
    }
    else if (cycle >= slowTime && cycle < normalTime)
    {
        remaining = normalTime - cycle;
    }
    else
    {
        remaining = totalCycle - cycle;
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
    
    else if (cycle >= slowTime && cycle < normalTime)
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
    else
    {
        DrawText(
            TextFormat ("Super Rapido: %d s", remaining),
            xTexto,
            65,
            20,
            SKYBLUE

        );

        DrawText(
            "SUPER RAPIDO",
            10,
            40,
            30,
            SKYBLUE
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