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

    invencible = false;
    tiempoInvencible = 0.0f;
}

void Player::Update(float time)
{
    // Temporizador invencibilidad
    if (invencible)
    {
        tiempoInvencible -= GetFrameTime();

        if (tiempoInvencible <= 0)
        {
            invencible = false;
            tiempoInvencible = 0;
        }
    }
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
    

}

void Player::Draw(float time)
{

    int borde = 3;
    Rectangle src = { 0, 0, (float)texturaNave.width, (float)texturaNave.height };
    Color colorBorde = { 0, 0, 0, 220 };

    DrawTexturePro(texturaNave, src,
        { player.x - borde, player.y,        player.width, player.height }, {0,0}, 0.0f, colorBorde);
    DrawTexturePro(texturaNave, src,
        { player.x + borde, player.y,        player.width, player.height }, {0,0}, 0.0f, colorBorde);
    DrawTexturePro(texturaNave, src,
        { player.x,         player.y - borde, player.width, player.height }, {0,0}, 0.0f, colorBorde);
    DrawTexturePro(texturaNave, src,
        { player.x,         player.y + borde, player.width, player.height }, {0,0}, 0.0f, colorBorde);

    // Nave real encima
    DrawTexturePro(texturaNave, src, player, { 0, 0 }, 0.0f, WHITE);
    auto Sombra = [](const char* txt, int x, int y, int size, Color color) {
        DrawText(txt, x + 2, y + 2, size, { 0, 0, 0, 210 });
        DrawText(txt, x,     y,     size, color);
    };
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
    int xTexto = GetScreenWidth() - 220;
    Sombra(TextFormat("Tiempo: %.0f s", time), xTexto, 40, 22, PURPLE);

    if (slowMode)
    {
        Sombra(TextFormat("Lento: %d s", remaining), xTexto, 68, 22, RED);
        // Aviso grande centrado — parpadeante
        if ((int)(time * 4) % 2 == 0)
            Sombra("!! MODO LENTO - PELIGRO !!", GetScreenWidth()/2 - MeasureText("!! MODO LENTO - PELIGRO !!", 36)/2, 40, 36, RED);
        else
            Sombra("!! MODO LENTO - PELIGRO !!", GetScreenWidth()/2 - MeasureText("!! MODO LENTO - PELIGRO !!", 36)/2, 40, 36, {200, 0, 0, 255});
    }
    else if (cycle >= slowTime && cycle < normalTime)
    {
        Sombra(TextFormat("Normal: %d s", remaining), xTexto, 68, 22, { 80, 220, 80, 255 });
        Sombra("VELOCIDAD NORMAL", 10, 40, 34, { 80, 220, 80, 255 });
    }
    else
    {
        Sombra(TextFormat("Super Rapido: %d s", remaining), xTexto, 68, 22, SKYBLUE);
        Sombra("!! SUPER RAPIDO !!", 10, 40, 34, SKYBLUE);
    }

    // Vidas
    Sombra(TextFormat("Vidas: %i", vidas), 10, 82, 32, RED);

}

// ===============================
// Función para perder vidas
// ===============================

void Player::PerderVida()
{
    if (invencible)
        return;

    vidas--;

    invencible = true;
    tiempoInvencible = 1.5f;
}

// ===============================
// Verificar si el jugador murió
// ===============================

bool Player::EstaMuerto()
{
    return vidas <= 0;
}