// ====================================
// SpaceInvaders.cpp
// ====================================

#include "raylib.h"
#include "./headers/SpaceInvaders.h"
#include "./headers/player.h"
#include "./headers/enemy.h"
#include "./headers/bullet.h"

#include <vector>
#include <string>

void GameSpaceInvaders(int& monedas)
{
    SetWindowTitle("SPACE INVADERS - GAME");

    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    int puntuacion = 0;

    bool mostrandoGameOver = false;
    bool victoria = false;
    bool volverAlMenu = false;

    Player player;

    // ====================================
    // ENEMIGOS
    // ====================================

    std::vector<Enemy> enemies;

    int margenIzquierdo = 350;
    int separacionX = 95;

    for (int fila = 0; fila < 3; fila++)
    {
        for (int col = 0; col < 7; col++)
        {
            int enemyType;

            if (fila == 0)
                enemyType = 0;
            else if (fila == 1)
                enemyType = 1;
            else
                enemyType = 2;

            enemies.push_back(
                Enemy(
                    margenIzquierdo + 20 + (col * separacionX),
                    80 + fila * 80,
                    enemyType
                )
            );
        }
    }

    // ====================================
    // BALAS
    // ====================================

    std::vector<Bullet> bullets;

    // ====================================
    // LOOP PRINCIPAL
    // ====================================

    while (!WindowShouldClose() && !volverAlMenu)
    {
        screenWidth = GetScreenWidth();
        screenHeight = GetScreenHeight();

        float time = GetTime();

        // ====================================
        // PLAYER
        // ====================================

        player.Update(time);

        // ====================================
        // DISPARAR
        // ====================================

        if (IsKeyPressed(KEY_SPACE))
        {
            bullets.push_back(
                Bullet(
                    player.player.x + player.player.width / 2,
                    player.player.y
                )
            );
        }

        // ====================================
        // UPDATE BALAS
        // ====================================

        for (int i = 0; i < bullets.size(); i++)
        {
            bullets[i].Update();

            // BORRAR BALAS FUERA DE PANTALLA
            if (bullets[i].bullet.y < -20)
            {
                bullets.erase(bullets.begin() + i);
                i--;
            }
        }

        // ====================================
        // UPDATE ENEMIGOS
        // ====================================

        for (int i = 0; i < enemies.size(); i++)
        {
            enemies[i].Update();

            // GAME OVER SI LLEGAN ABAJO
            if (
                enemies[i].enemy.y +
                enemies[i].enemy.height
                >= screenHeight - 80
            )
            {
                mostrandoGameOver = true;
            }
        }

        // ====================================
        // COLISIONES BALAS VS ENEMIGOS
        // ====================================

        for (int b = 0; b < bullets.size(); b++)
        {
            for (int e = 0; e < enemies.size(); e++)
            {
                if (
                    CheckCollisionRecs(
                        bullets[b].bullet,
                        enemies[e].enemy
                    )
                )
                {
                    enemies.erase(enemies.begin() + e);

                    bullets.erase(bullets.begin() + b);

                    puntuacion += 100;

                    b--;

                    break;
                }
            }
        }

        // ====================================
        // VICTORIA
        // ====================================

        if (enemies.empty())
        {
            victoria = true;
        }

        // ====================================
        // ATAJOS DEBUG
        // ====================================

        if (IsKeyPressed(KEY_G))
        {
            mostrandoGameOver = true;
        }

        if (IsKeyPressed(KEY_V))
        {
            victoria = true;
        }

        // ====================================
        // DRAW
        // ====================================

        BeginDrawing();

        ClearBackground(BLACK);

        // ====================================
        // JUEGO
        // ====================================

        if (!mostrandoGameOver && !victoria)
        {
            // ESTRELLAS

            for (int i = 0; i < 120; i++)
            {
                DrawPixel(
                    GetRandomValue(0, GetScreenWidth()),
                    GetRandomValue(0, GetScreenHeight()),
                    WHITE
                );
            }

            // PLAYER

            player.Draw(time);

            // ENEMIGOS

            for (int i = 0; i < enemies.size(); i++)
            {
                enemies[i].Draw();
            }

            // BALAS

            for (int i = 0; i < bullets.size(); i++)
            {
                bullets[i].Draw();
            }

            // UI

            DrawText(
                TextFormat("SCORE: %06d", puntuacion),
                20,
                10,
                20,
                WHITE
            );

            DrawText(
                TextFormat("MONEDAS: %d", monedas),
                screenWidth - 180,
                10,
                20,
                YELLOW
            );
        }

        // ====================================
        // GAME OVER
        // ====================================

        else if (mostrandoGameOver)
        {
            const char *mensaje = "GAME OVER";

            int ancho = MeasureText(mensaje, 50);

            DrawText(
                mensaje,
                screenWidth/2 - ancho/2,
                screenHeight/2 - 80,
                50,
                RED
            );

            std::string scoreText =
                "PUNTUACION FINAL: " +
                std::to_string(puntuacion);

            int anchoScore =
                MeasureText(scoreText.c_str(), 25);

            DrawText(
                scoreText.c_str(),
                screenWidth/2 - anchoScore/2,
                screenHeight/2 - 20,
                25,
                WHITE
            );

            DrawText(
                "PRESIONA [ENTER] PARA VOLVER",
                screenWidth/2 - 250,
                screenHeight/2 + 60,
                20,
                YELLOW
            );

            if (IsKeyPressed(KEY_ENTER))
            {
                volverAlMenu = true;
            }
        }

        // ====================================
        // VICTORIA
        // ====================================

        else if (victoria)
        {
            const char *mensaje = "VICTORIA!";

            int ancho = MeasureText(mensaje, 50);

            DrawText(
                mensaje,
                screenWidth/2 - ancho/2,
                screenHeight/2 - 80,
                50,
                GREEN
            );

            DrawText(
                "PRESIONA [ENTER] PARA VOLVER",
                screenWidth/2 - 250,
                screenHeight/2 + 60,
                20,
                YELLOW
            );

            if (IsKeyPressed(KEY_ENTER))
            {
                volverAlMenu = true;
            }
        }

        EndDrawing();
    }

    SetWindowTitle("SPACE INVADERS - MENU CLASSIC");
}