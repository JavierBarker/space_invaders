// ====================================
// SpaceInvaders.cpp  —  Galaga Edition
// ====================================

#include "raylib.h"
#include "./headers/SpaceInvaders.h"
#include "./headers/player.h"
#include "./headers/enemy.h"
#include "./headers/bullet.h"
#include "./headers/assets.h"

#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <algorithm>

static const int   G_FILAS      = 5;
static const int   G_COLS       = 10;
static const float G_SEP_X      = 58.0f;
static const float G_SEP_Y      = 52.0f;
static const float G_BORDE_IZQ  = 350.0f;
static const float G_BORDE_DER_OFFSET = 350.0f;
static const float G_MARGEN_TOP =  70.0f;
static const float G_ENEMY_W    = 36.0f;
static const float G_ENEMY_H    = 32.0f;
static const float G_MARGEN_IZQ = G_BORDE_IZQ + 10.0f;

// Margen que se resta a cada lado del hitbox de enemigos y jugador.
// Sube este valor para hacer la hitbox aun mas pequena.
static const float G_HIT_MARGEN = 10.0f;

static const int G_COLS_POR_FILA[G_FILAS] = { 10, 8, 6, 4, 4 };

struct EnemyState
{
    Enemy   obj;
    int     gridRow;
    int     gridCol;
    float   baseTargetX;
    float   baseTargetY;
    float   targetX;
    float   targetY;
    float   currentX;
    float   currentY;
    bool    enFormacion;
    bool    enDive;
    bool    vivo;

    float   diveT;
    float   diveDuracion;
    float   diveStartX, diveStartY;
    float   diveCtrlX,  diveCtrlY;
    float   diveEndX,   diveEndY;

    bool    enEntrada;
    float   entradaT;
    float   entradaDuracion;
    float   entradaStartX, entradaStartY;
    float   entradaCtrlX,  entradaCtrlY;

    EnemyState(float tx, float ty, int tipo)
        : obj(tx, ty, tipo)
        , gridRow(0), gridCol(0)
        , baseTargetX(tx), baseTargetY(ty)
        , targetX(tx), targetY(ty)
        , currentX(tx), currentY(ty)
        , enFormacion(false), enDive(false), vivo(true)
        , diveT(0), diveDuracion(2.0f)
        , diveStartX(0), diveStartY(0)
        , diveCtrlX(0), diveCtrlY(0)
        , diveEndX(0), diveEndY(0)
        , enEntrada(true), entradaT(0), entradaDuracion(1.5f)
        , entradaStartX(0), entradaStartY(-60.0f)
        , entradaCtrlX(0), entradaCtrlY(0)
    {}
};

struct EnemyBullet
{
    Rectangle rect;
    float velY;
    bool  activa;
};

static float BezierX(float t, float x0, float cx, float x1)
{
    float u = 1.0f - t;
    return u*u*x0 + 2*u*t*cx + t*t*x1;
}

static float BezierY(float t, float y0, float cy, float y1)
{
    float u = 1.0f - t;
    return u*u*y0 + 2*u*t*cy + t*t*y1;
}

// ===============================
// Dibuja corazones pixel arcade
// ===============================
static void DrawHeart(float x, float y, float scale, Color color)
{
    DrawCircle(
        (int)(x + 6 * scale),
        (int)(y + 6 * scale),
        6 * scale,
        color
    );

    DrawCircle(
        (int)(x + 18 * scale),
        (int)(y + 6 * scale),
        6 * scale,
        color
    );

    Vector2 p1 = {
        x - 1 * scale,
        y + 10 * scale
    };

    Vector2 p2 = {
        x + 24 * scale,
        y + 10 * scale
    };

    Vector2 p3 = {
        x + 12 * scale,
        y + 28 * scale
    };

    DrawTriangle(p1, p2, p3, color);
}

// Devuelve el rect encogido por G_HIT_MARGEN en todos los lados
static Rectangle HitRect(Rectangle r)
{
    return {
        r.x      + G_HIT_MARGEN,
        r.y      + G_HIT_MARGEN,
        r.width  - G_HIT_MARGEN * 2.0f,
        r.height - G_HIT_MARGEN * 2.0f
    };
}

void GameSpaceInvaders(int& monedas)
{
    SetWindowTitle("SPACE INVADERS - GAME");

    int screenWidth  = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    int   puntuacion        = 0;
    int   nivel             = 1;
    bool  mostrandoGameOver = false;
    bool  volverAlMenu      = false;

    auto calcDificultad = [&](int lvl, float& velFormacion,
                               float& probDisparo,
                               float& velBalaEnemiga,
                               float& frecDive,
                               int&   maxDivesSimultaneos,
                               float& bajadaPorRebote)
    {
        velFormacion = 30.0f + (lvl - 1) * 15.0f;
        if (velFormacion > 160.0f) velFormacion = 160.0f;

        probDisparo = (lvl <= 1) ? 0.0f : 0.0003f + (lvl - 2) * 0.0008f;
        if (probDisparo > 0.008f) probDisparo = 0.008f;

        velBalaEnemiga = 180.0f + (lvl - 1) * 40.0f;
        if (velBalaEnemiga > 600.0f) velBalaEnemiga = 600.0f;

        frecDive = (lvl <= 1) ? 99999.0f : 10.0f - (lvl - 2) * 1.5f;
        if (frecDive < 1.0f) frecDive = 1.0f;

        maxDivesSimultaneos = (lvl <= 1) ? 0 : 1 + ((lvl - 2) / 2);
        if (maxDivesSimultaneos > 5) maxDivesSimultaneos = 5;

        bajadaPorRebote = 22.0f + (lvl - 1) * 0.55f;
        if (bajadaPorRebote > 50.0f) bajadaPorRebote = 50.0f;
    };

    float velFormacion, probDisparo, velBalaEnemiga, frecDive, bajadaPorRebote;
    int   maxDivesSimultaneos;

    calcDificultad(nivel, velFormacion, probDisparo,
                   velBalaEnemiga, frecDive,
                   maxDivesSimultaneos, bajadaPorRebote);

    Player player;

    std::vector<EnemyState>  enemigos;
    std::vector<EnemyBullet> balasEnemigo;
    std::vector<Bullet>      balasJugador;

    int   filaActual    = 0;
    float timerSiguFila = 999.0f;

    float formDirX    =  1.0f;
    float formOffsetX =  0.0f;
    float formOffsetY =  0.0f;

    auto lanzarFila = [&](int fila)
    {
        calcDificultad(nivel, velFormacion, probDisparo,
                       velBalaEnemiga, frecDive,
                       maxDivesSimultaneos, bajadaPorRebote);

        int filaLocal = fila % G_FILAS;
        int colsFila  = G_COLS_POR_FILA[filaLocal];
        int enemyType = filaLocal;

        float anchoTotal = (G_COLS - 1) * G_SEP_X;
        float centroForm = G_MARGEN_IZQ + anchoTotal / 2.0f;
        float anchoFila  = (colsFila - 1) * G_SEP_X;
        float inicioFila = centroForm - anchoFila / 2.0f;

        for (int col = 0; col < colsFila; col++)
        {
            float tx = inicioFila + col * G_SEP_X;
            float ty = G_MARGEN_TOP + filaLocal * G_SEP_Y;

            EnemyState es(tx, ty, enemyType);

            es.gridRow      = filaLocal;
            es.gridCol      = col;
            es.baseTargetX  = tx;
            es.baseTargetY  = ty;
            es.targetX      = tx;
            es.targetY      = ty;

            float distAlCentro = fabsf(col - (colsFila - 1) / 2.0f);
            float maxDist      = (colsFila - 1) / 2.0f;
            float delayCol     = (maxDist - distAlCentro) * 0.09f;

            es.entradaDuracion = 1.1f;
            es.entradaCtrlY    = delayCol;

            bool desdeIzq = (col < colsFila / 2);

            es.entradaStartX = desdeIzq
                             ? G_BORDE_IZQ - 80.0f
                             : (float)screenWidth - G_BORDE_DER_OFFSET + 80.0f;

            es.entradaStartY = -50.0f;

            es.entradaCtrlX = desdeIzq
                            ? G_BORDE_IZQ + (float)screenWidth * 0.15f
                            : (float)screenWidth - G_BORDE_DER_OFFSET
                              - (float)screenWidth * 0.15f;

            es.currentX = es.entradaStartX;
            es.currentY = -200.0f;

            enemigos.push_back(es);
        }
    };

    auto lanzarOleada = [&]()
    {
        if (enemigos.empty())
        {
            for (int f = 0; f < G_FILAS; f++)
            {
                lanzarFila(filaActual + f);

                int colsFila = G_COLS_POR_FILA[f % G_FILAS];
                int inicio   = (int)enemigos.size() - colsFila;

                for (int c = inicio; c < (int)enemigos.size(); c++)
                    enemigos[c].entradaCtrlY += f * 0.7f;
            }
        }
        else
        {
            formOffsetX = 0.0f;
            formOffsetY = 0.0f;
            formDirX    = 1.0f;

            float limIzq = G_BORDE_IZQ;
            float limDer = (float)screenWidth - G_BORDE_DER_OFFSET;

            for (auto& es : enemigos)
            {
                es.targetX = es.baseTargetX;
                es.targetY = es.baseTargetY;

                es.enFormacion = false;
                es.enDive      = false;
                es.enEntrada   = true;
                es.entradaT    = 0;

                int colsFila = G_COLS_POR_FILA[es.gridRow];
                bool desdeIzq = (es.gridCol < colsFila / 2);

                float ctrlRaw = desdeIzq
                    ? limIzq + (float)screenWidth * 0.12f
                    : limDer - (float)screenWidth * 0.12f;

                es.entradaCtrlX  = fmaxf(limIzq, fminf(limDer, ctrlRaw));
                es.entradaCtrlY  = 0.0f;
                es.entradaStartY = -50.0f;

                if (es.vivo)
                {
                    es.entradaStartX   = es.currentX;
                    es.entradaStartY   = es.currentY;
                    es.entradaDuracion = 0.9f + es.gridRow * 0.1f;
                }
                else
                {
                    es.vivo            = true;
                    es.entradaStartX   = desdeIzq ? limIzq - 80.0f : limDer + 80.0f;
                    es.entradaDuracion = 1.1f + es.gridRow * 0.15f;
                    es.currentX        = es.entradaStartX;
                    es.currentY        = -200.0f;
                }
            }
        }

        filaActual += G_FILAS;

        if ((filaActual / G_FILAS) % 2 == 0)
        {
            nivel++;

            calcDificultad(nivel, velFormacion, probDisparo,
                           velBalaEnemiga, frecDive,
                           maxDivesSimultaneos, bajadaPorRebote);
        }

        timerSiguFila = 999.0f;
    };

    lanzarOleada();

    float timerDive    = 0.0f;
    int   divesActivos = 0;

    while (!WindowShouldClose() && !volverAlMenu)
    {
        ActualizarMusica();

        screenWidth  = GetScreenWidth();
        screenHeight = GetScreenHeight();

        float dt   = GetFrameTime();
        float time = GetTime();

        player.Update(time);

        if (!mostrandoGameOver)
        {
            if (IsKeyPressed(KEY_SPACE))
            {
                balasJugador.push_back(
                    Bullet(
                        player.player.x + player.player.width / 2,
                        player.player.y
                    )
                );
            }
        }

        for (int i = (int)balasJugador.size() - 1; i >= 0; i--)
        {
            balasJugador[i].Update();

            if (balasJugador[i].bullet.y < -20)
                balasJugador.erase(balasJugador.begin() + i);
        }

        if (!mostrandoGameOver)
        {
            {
                float limIzq     = G_BORDE_IZQ + G_ENEMY_W / 2.0f;
                float limDer     = (float)screenWidth - G_BORDE_DER_OFFSET;
                float anchoTotal = (G_COLS - 1) * G_SEP_X + G_ENEMY_W;

                formOffsetX += velFormacion * formDirX * dt;

                float formIzq = G_MARGEN_IZQ + formOffsetX;
                float formDer = formIzq + anchoTotal;

                bool reboto = false;

                if (formDer >= limDer && formDirX > 0)
                {
                    formOffsetX = limDer - G_MARGEN_IZQ - anchoTotal;
                    formDirX    = -1.0f;
                    reboto      = true;
                }
                else if (formIzq <= limIzq && formDirX < 0)
                {
                    formOffsetX = limIzq - G_MARGEN_IZQ;
                    formDirX    = 1.0f;
                    reboto      = true;
                }

                if (reboto)
                    formOffsetY += bajadaPorRebote;
            }

            timerDive += dt;

            divesActivos = 0;

            for (auto& es : enemigos)
                if (es.enDive)
                    divesActivos++;

            bool puedeLanzar =
                timerDive >= frecDive &&
                divesActivos < maxDivesSimultaneos;

            if (puedeLanzar)
            {
                std::vector<int> candidatos;

                for (int i = 0; i < (int)enemigos.size(); i++)
                {
                    if (enemigos[i].vivo &&
                        enemigos[i].enFormacion &&
                        !enemigos[i].enDive)
                    {
                        candidatos.push_back(i);
                    }
                }

                if (!candidatos.empty())
                {
                    int idx = candidatos[
                        GetRandomValue(0, (int)candidatos.size() - 1)
                    ];

                    EnemyState& es = enemigos[idx];

                    es.enDive      = true;
                    es.enFormacion = false;
                    es.diveT       = 0;

                    es.diveDuracion = 2.2f - (nivel - 1) * 0.12f;

                    if (es.diveDuracion < 1.0f)
                        es.diveDuracion = 1.0f;

                    es.diveStartX = es.currentX;
                    es.diveStartY = es.currentY;

                    float midX = (es.currentX + player.player.x) / 2.0f;
                    float midY = (es.currentY + player.player.y) / 2.0f;

                    float lado =
                        (GetRandomValue(0,1) == 0) ? 1.0f : -1.0f;

                    es.diveCtrlX = midX + lado * 160.0f;
                    es.diveCtrlY = midY - 50.0f;

                    es.diveEndX =
                        player.player.x + player.player.width / 2;

                    es.diveEndY =
                        (float)screenHeight + 60.0f;

                    timerDive = 0;
                }
            }

            // Update enemigos
            for (auto& es : enemigos)
            {
                if (!es.vivo) continue;

                if (es.enEntrada)
                {
                    if (es.entradaCtrlY > 0.0f)
                    {
                        es.entradaCtrlY -= dt;
                        es.currentX = es.entradaStartX;
                        es.currentY = -200.0f;
                    }
                    else
                    {
                        float speed = 1.0f / es.entradaDuracion;

                        es.entradaT += dt * speed;

                        if (es.entradaT >= 1.0f)
                        {
                            es.entradaT    = 1.0f;
                            es.enEntrada   = false;
                            es.enFormacion = true;

                            es.currentX = es.targetX + formOffsetX;
                            es.currentY = es.targetY + formOffsetY;
                        }
                        else
                        {
                            float ctrlY =
                                (float)screenHeight * 0.18f;

                            es.currentX =
                                BezierX(es.entradaT,
                                        es.entradaStartX,
                                        es.entradaCtrlX,
                                        es.targetX);

                            es.currentY =
                                BezierY(es.entradaT,
                                        es.entradaStartY,
                                        ctrlY,
                                        es.targetY + formOffsetY);
                        }
                    }
                }
                else if (es.enFormacion)
                {
                    es.currentX = es.targetX + formOffsetX;
                    es.currentY = es.targetY + formOffsetY;

                    es.currentY +=
                        sinf(time * 1.5f + es.gridCol * 0.4f) * 4.0f;
                }
                else if (es.enDive)
                {
                    float speed = 1.0f / es.diveDuracion;

                    es.diveT += dt * speed;

                    if (es.diveT >= 1.0f)
                    {
                        es.diveT       = 0;
                        es.enDive      = false;
                        es.enFormacion = false;
                        es.enEntrada   = true;

                        es.entradaT = 0;
                        es.entradaDuracion = 1.4f;

                        float limIzq2 = G_BORDE_IZQ;
                        float limDer2 =
                            (float)screenWidth - G_BORDE_DER_OFFSET;

                        es.entradaStartX =
                            (float)GetRandomValue((int)limIzq2,
                                                  (int)limDer2);

                        es.entradaStartY = -60.0f;

                        es.entradaCtrlX =
                            fmaxf(limIzq2,
                                  fminf(limDer2,
                                        es.targetX + formOffsetX));

                        es.entradaCtrlY = 0.0f;
                    }
                    else
                    {
                        es.currentX =
                            BezierX(es.diveT,
                                    es.diveStartX,
                                    es.diveCtrlX,
                                    es.diveEndX);

                        es.currentY =
                            BezierY(es.diveT,
                                    es.diveStartY,
                                    es.diveCtrlY,
                                    es.diveEndY);
                    }
                }

                es.obj.enemy.x =
                    (int)es.currentX - (int)(G_ENEMY_W / 2);

                es.obj.enemy.y =
                    (int)es.currentY - (int)(G_ENEMY_H / 2);

                // Colision directa enemigo vs jugador
                if (CheckCollisionRecs(
                        HitRect(es.obj.enemy),
                        HitRect(player.player)))
                {
                    player.PerderVida();

                    es.vivo = false;

                    if (player.EstaMuerto())
                    {
                        PlaySound(sonidoGameOver);
                        mostrandoGameOver = true;
                    }
                }
            }

            // Disparos enemigos
            for (auto& es : enemigos)
            {
                if (!es.vivo) continue;

                if (es.currentY < 0 ||
                    es.currentY > screenHeight)
                    continue;

                if ((float)GetRandomValue(0, 10000) / 10000.0f
                    < probDisparo)
                {
                    EnemyBullet eb;

                    eb.rect = {
                        es.currentX - 3,
                        es.currentY + G_ENEMY_H / 2,
                        6,
                        18
                    };

                    eb.velY   = velBalaEnemiga;
                    eb.activa = true;

                    balasEnemigo.push_back(eb);
                }
            }

            // Movimiento y colisiones balas enemigas
            for (int i = (int)balasEnemigo.size() - 1; i >= 0; i--)
            {
                balasEnemigo[i].rect.y +=
                    balasEnemigo[i].velY * dt;

                if (balasEnemigo[i].rect.y > screenHeight + 20)
                {
                    balasEnemigo.erase(
                        balasEnemigo.begin() + i
                    );

                    continue;
                }

                if (CheckCollisionRecs(
                        balasEnemigo[i].rect,
                        HitRect(player.player)))
                {
                    player.PerderVida();

                    balasEnemigo.erase(
                        balasEnemigo.begin() + i
                    );

                    if (player.EstaMuerto())
                    {
                        PlaySound(sonidoGameOver);
                        mostrandoGameOver = true;
                    }
                }
            }

            // Colisiones balas jugador vs enemigos
            for (int b = (int)balasJugador.size() - 1; b >= 0; b--)
            {
                for (auto& es : enemigos)
                {
                    if (!es.vivo) continue;

                    if (CheckCollisionRecs(
                            balasJugador[b].bullet,
                            HitRect(es.obj.enemy)))
                    {
                        es.vivo = false;

                        puntuacion +=
                            (es.enDive) ? 160 : 100;

                        balasJugador.erase(
                            balasJugador.begin() + b
                        );

                        b--;

                        break;
                    }
                }
            }

            // Oleadas continuas
            int vivosEnPantalla = 0;

            for (auto& es : enemigos)
                if (es.vivo)
                    vivosEnPantalla++;

            if (vivosEnPantalla <=
                G_COLS_POR_FILA[G_FILAS - 1])
            {
                lanzarOleada();
            }
        }

        if (IsKeyPressed(KEY_G))
            mostrandoGameOver = true;

        BeginDrawing();

        ClearBackground(BLACK);

        for (int i = 0; i < 120; i++)
        {
            DrawPixel(
                GetRandomValue(0, screenWidth),
                GetRandomValue(0, screenHeight),
                WHITE
            );
        }

        if (!mostrandoGameOver)
        {
            player.Draw(time);

            for (auto& es : enemigos)
            {
                if (!es.vivo) continue;

                es.obj.enemy.x =
                    (int)es.currentX - (int)(G_ENEMY_W / 2);

                es.obj.enemy.y =
                    (int)es.currentY - (int)(G_ENEMY_H / 2);

                es.obj.Draw();
            }

            for (auto& b : balasJugador)
                b.Draw();

            for (auto& eb : balasEnemigo)
                DrawRectangleRec(eb.rect, RED);

            DrawText(
                TextFormat("SCORE: %06d", puntuacion),
                20, 10, 20, WHITE
            );

            DrawText(
                TextFormat("LEVEL: %d", nivel),
                20, 75, 20, SKYBLUE
            );

            DrawText(
                TextFormat("MONEDAS: %d", monedas),
                screenWidth - 180, 10, 20, YELLOW
            );

            // ===============================
            // DIBUJAR VIDAS CON CORAZONES
            // ===============================
            for (int i = 0; i < player.vidas; i++)
{
    DrawHeart(
        screenWidth - 180 + (i * 40),
        45,
        1.0f,
        RED
    );
}

        }
        else
        {
            const char* msg = "GAME OVER";

            int ancho =
                MeasureText(msg, 50);

            DrawText(
                msg,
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

            std::string nivelText =
                "NIVEL ALCANZADO: " +
                std::to_string(nivel);

            int anchoNivel =
                MeasureText(nivelText.c_str(), 20);

            DrawText(
                nivelText.c_str(),
                screenWidth/2 - anchoNivel/2,
                screenHeight/2 + 20,
                20,
                SKYBLUE
            );

            DrawText(
                "PRESIONA [ENTER] PARA VOLVER",
                screenWidth/2 - 250,
                screenHeight/2 + 60,
                20,
                YELLOW
            );

            if (IsKeyPressed(KEY_ENTER))
                volverAlMenu = true;
        }

        EndDrawing();
    }

    SetWindowTitle("SPACE INVADERS - MENU CLASSIC");
}