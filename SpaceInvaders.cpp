// ====================================
// SpaceInvaders.cpp  —  Galaga Edition
// ====================================

#include "raylib.h"
#include "./headers/SpaceInvaders.h"
#include "./headers/player.h"
#include "./headers/enemy.h"
#include "./headers/bullet.h"
#include "./headers/assets.h"
#include "./apis/ApiClient.h"

#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <thread>

// Filas fijas; columnas se calculan dinámicamente según nivel
static const int G_FILAS = 5;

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

static Rectangle HitRect(Rectangle r, float margen)
{
    return {
        r.x      + margen,
        r.y      + margen,
        r.width  - margen * 2.0f,
        r.height - margen * 2.0f
    };
}

<<<<<<< HEAD
void GameSpaceInvaders(int& tokens)
=======
void GameSpaceInvaders(int& tokens, ApiClient& apiClient, long long idPartida)
>>>>>>> bbaabc5bd164039619f367d8c39428d5872ce675
{
    SetWindowTitle("SPACE INVADERS - GAME");

    int screenWidth  = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    auto calcLayout = [&](int sw, int sh,
                          float& G_BORDE_IZQ,
                          float& G_BORDE_DER_OFFSET,
                          float& G_MARGEN_TOP,
                          float& G_ENEMY_W,
                          float& G_ENEMY_H,
                          float& G_SEP_X,
                          float& G_SEP_Y,
                          float& G_MARGEN_IZQ,
                          float& G_HIT_MARGEN)
    {
        G_BORDE_IZQ        = sw * 0.10f;   // CAMBIO: era 0.20f — más área de juego
        G_BORDE_DER_OFFSET = sw * 0.10f;   // CAMBIO: era 0.20f
        G_MARGEN_TOP       = sh * 0.08f;
        G_ENEMY_W          = sw * 0.019f;
        G_ENEMY_H          = sh * 0.044f;
        G_SEP_X            = sw * 0.055f;  // CAMBIO: era 0.030f — más separación
        G_SEP_Y            = sh * 0.072f;
        G_MARGEN_IZQ       = G_BORDE_IZQ + sw * 0.005f;
        G_HIT_MARGEN       = sw * 0.005f;
    };

    float G_BORDE_IZQ, G_BORDE_DER_OFFSET, G_MARGEN_TOP;
    float G_ENEMY_W, G_ENEMY_H, G_SEP_X, G_SEP_Y;
    float G_MARGEN_IZQ, G_HIT_MARGEN;

    calcLayout(screenWidth, screenHeight,
               G_BORDE_IZQ, G_BORDE_DER_OFFSET, G_MARGEN_TOP,
               G_ENEMY_W, G_ENEMY_H, G_SEP_X, G_SEP_Y,
               G_MARGEN_IZQ, G_HIT_MARGEN);

    int   puntuacion        = 0;
    int   nivel             = 1;
    bool  mostrandoGameOver = false;
    bool  volverAlMenu      = false;
    bool  partidaFinalizada = false;
    float tiempoJuego       = 0.0f;

    int G_COLS_MAX = 14;
    std::vector<int> G_COLS_POR_FILA = { 14, 12, 10, 8, 8 };

    auto escalarFormacion = [&]()
    {
        int bonus = (nivel - 1) / 2;
        G_COLS_POR_FILA = {
            std::min(10 + bonus, 14),
            std::min( 8 + bonus, 12),
            std::min( 6 + bonus, 10),
            std::min( 4 + bonus,  8),
            std::min( 4 + bonus,  8)
        };
        G_COLS_MAX = *std::max_element(G_COLS_POR_FILA.begin(), G_COLS_POR_FILA.end());
    };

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

        bajadaPorRebote = screenHeight * 0.030f + (lvl - 1) * (screenHeight * 0.0008f);
        if (bajadaPorRebote > screenHeight * 0.07f)
            bajadaPorRebote = screenHeight * 0.07f;
    };

    float velFormacion, probDisparo, velBalaEnemiga, frecDive, bajadaPorRebote;
    int   maxDivesSimultaneos;
    calcDificultad(nivel, velFormacion, probDisparo,
                   velBalaEnemiga, frecDive, maxDivesSimultaneos, bajadaPorRebote);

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
                       velBalaEnemiga, frecDive, maxDivesSimultaneos, bajadaPorRebote);

        int filaLocal = fila % G_FILAS;
        int colsFila  = G_COLS_POR_FILA[filaLocal];
        int enemyType = filaLocal;

        float anchoTotal = (G_COLS_MAX - 1) * G_SEP_X;
        float centroForm = G_MARGEN_IZQ + anchoTotal / 2.0f;
        float anchoFila  = (colsFila - 1) * G_SEP_X;
        float inicioFila = centroForm - anchoFila / 2.0f;

        float offscreen = screenWidth * 0.06f;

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

            bool desdeIzq    = (col < colsFila / 2);
            es.entradaStartX = desdeIzq
                             ? G_BORDE_IZQ - offscreen
                             : (float)screenWidth - G_BORDE_DER_OFFSET + offscreen;
            es.entradaStartY = -50.0f;
            es.entradaCtrlX  = desdeIzq
                             ? G_BORDE_IZQ  + (float)screenWidth * 0.15f
                             : (float)screenWidth - G_BORDE_DER_OFFSET
                               - (float)screenWidth * 0.15f;

            es.currentX = es.entradaStartX;
            es.currentY = -200.0f;

            enemigos.push_back(es);
        }
    };

    auto reportarScoreActual = [&](int score, int nivel)
    {
        if (idPartida > 0)
        {
            long long partidaIdLocal = idPartida;
            ApiClient* apiPtr = &apiClient;
            std::thread([partidaIdLocal, score, nivel, apiPtr]() {
                std::string mensajeError;
                apiPtr->reportarScore(partidaIdLocal, score, nivel, mensajeError);
            }).detach();
        }
    };

    auto finalizarPartidaActual = [&](const std::string& resultado)
    {
        if (idPartida > 0 && !partidaFinalizada)
        {
            // Marcar como finalizada inmediatamente para evitar llamadas duplicadas
            partidaFinalizada = true;
            long long partidaIdLocal = idPartida;
            int puntuacionLocal = puntuacion;
            int nivelLocal = nivel;
            int duracionSeg = (int)tiempoJuego;
            int tokensGanados = nivel > 1 ? (nivel - 1) * 10 :  0; // 10 tokens por nivel alcanzado
            std::thread([partidaIdLocal, puntuacionLocal, nivelLocal, duracionSeg, resultado, tokensGanados, &apiClient]() {
                std::string mensajeError;
                apiClient.finalizarPartida(partidaIdLocal, puntuacionLocal, nivelLocal, resultado, duracionSeg, tokensGanados, mensajeError);
            }).detach();
        }
    };

    auto lanzarOleada = [&]()
    {
        calcLayout(screenWidth, screenHeight,
                   G_BORDE_IZQ, G_BORDE_DER_OFFSET, G_MARGEN_TOP,
                   G_ENEMY_W, G_ENEMY_H, G_SEP_X, G_SEP_Y,
                   G_MARGEN_IZQ, G_HIT_MARGEN);

        escalarFormacion();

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

                int  colsFila = G_COLS_POR_FILA[es.gridRow];
                bool desdeIzq = (es.gridCol < colsFila / 2);

                float ctrlRaw  = desdeIzq
                    ? limIzq + (float)screenWidth * 0.12f
                    : limDer - (float)screenWidth * 0.12f;
                es.entradaCtrlX  = fmaxf(limIzq, fminf(limDer, ctrlRaw));
                es.entradaCtrlY  = 0.0f;
                es.entradaStartY = -50.0f;

                float offscreen = screenWidth * 0.06f;

                if (es.vivo)
                {
                    es.entradaStartX   = es.currentX;
                    es.entradaStartY   = es.currentY;
                    es.entradaDuracion = 0.9f + es.gridRow * 0.1f;
                }
                else
                {
                    es.vivo            = true;
                    es.entradaStartX   = desdeIzq ? limIzq - offscreen : limDer + offscreen;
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
            reportarScoreActual(puntuacion, nivel);
            calcDificultad(nivel, velFormacion, probDisparo,
                           velBalaEnemiga, frecDive, maxDivesSimultaneos, bajadaPorRebote);
        }

        timerSiguFila = 999.0f;
    };

    lanzarOleada();

    float timerDive    = 0.0f;
    int   divesActivos = 0;
    bool  usarFondoAlternativo = false;
    float fadeAlpha            = 1.0f;   // empieza en 1 → sin transición al inicio
    bool  fondoAnteriorEsLvl   = false;
    bool  enTransicion         = false;

    while (!WindowShouldClose() && !volverAlMenu)
    {
        ActualizarMusica();
        screenWidth  = GetScreenWidth();
        screenHeight = GetScreenHeight();

        calcLayout(screenWidth, screenHeight,
                   G_BORDE_IZQ, G_BORDE_DER_OFFSET, G_MARGEN_TOP,
                   G_ENEMY_W, G_ENEMY_H, G_SEP_X, G_SEP_Y,
                   G_MARGEN_IZQ, G_HIT_MARGEN);

        float dt   = GetFrameTime();
        tiempoJuego += dt;

        if (player.invencible)
        {
            player.tiempoInvencible -= dt;

            if (player.tiempoInvencible <= 0)
            {
                player.invencible = false;
            }
        }

        float time = GetTime();

        player.Update(time);
        float limJugIzq = G_BORDE_IZQ;
        float limJugDer = (float)screenWidth - G_BORDE_DER_OFFSET - player.player.width;
        if (player.player.x < limJugIzq) player.player.x = limJugIzq;
        if (player.player.x > limJugDer) player.player.x = limJugDer;

        float slowMult = player.slowMode ? 2.0f : 1.0f;

        if (!mostrandoGameOver)
        {
            if (IsKeyPressed(KEY_SPACE))
            {
                Bullet b(
                    player.player.x + player.player.width / 2,
                    player.player.y
                );
                if (player.slowMode) b.speed *= 2.0f;
                balasJugador.push_back(b);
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
                float anchoTotal = (G_COLS_MAX - 1) * G_SEP_X + G_ENEMY_W;

                formOffsetX += velFormacion * slowMult * formDirX * dt;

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
                    formDirX    =  1.0f;
                    reboto      = true;
                }

                if (reboto)
                    formOffsetY += bajadaPorRebote;
            }

            timerDive += dt;
            divesActivos = 0;
            for (auto& es : enemigos)
                if (es.enDive) divesActivos++;

            bool puedeLanzar = timerDive >= frecDive
                            && divesActivos < maxDivesSimultaneos;

            if (puedeLanzar)
            {
                std::vector<int> candidatos;
                for (int i = 0; i < (int)enemigos.size(); i++)
                {
                    if (enemigos[i].vivo       &&
                        enemigos[i].enFormacion &&
                        !enemigos[i].enDive)
                        candidatos.push_back(i);
                }

                if (!candidatos.empty())
                {
                    int idx = candidatos[GetRandomValue(0, (int)candidatos.size()-1)];
                    EnemyState& es = enemigos[idx];
                    es.enDive      = true;
                    es.enFormacion = false;
                    es.diveT       = 0;
                    es.diveDuracion = 2.2f - (nivel - 1) * 0.12f;
                    if (es.diveDuracion < 1.0f) es.diveDuracion = 1.0f;

                    es.diveStartX = es.currentX;
                    es.diveStartY = es.currentY;

                    float midX = (es.currentX + player.player.x) / 2.0f;
                    float midY = (es.currentY + player.player.y) / 2.0f;
                    float lado    = (GetRandomValue(0,1) == 0) ? 1.0f : -1.0f;
                    float diveOff = screenWidth * 0.083f;
                    es.diveCtrlX = midX + lado * diveOff;
                    es.diveCtrlY = midY - screenHeight * 0.07f;

                    es.diveEndX = player.player.x + player.player.width / 2;
                    es.diveEndY = (float)screenHeight + 60.0f;

                    timerDive = 0;
                }
            }

            for (auto& es : enemigos) {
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
                        float speed = slowMult / es.entradaDuracion;
                        es.entradaT += dt * speed;

                        if (es.entradaT >= 1.0f)
                        {
                            es.entradaT    = 1.0f;
                            es.enEntrada   = false;
                            es.enFormacion = true;
                            es.currentX    = es.targetX + formOffsetX;
                            es.currentY    = es.targetY + formOffsetY;
                        }
                        else
                        {
                            float ctrlY = (float)screenHeight * 0.18f;
                            es.currentX = BezierX(es.entradaT,
                                                  es.entradaStartX,
                                                  es.entradaCtrlX,
                                                  es.targetX);
                            es.currentY = BezierY(es.entradaT,
                                                  es.entradaStartY,
                                                  ctrlY,
                                                  es.targetY + formOffsetY);
                        }
                    }
                }
                else if (es.enFormacion)
                {
                    es.currentX  = es.targetX + formOffsetX;
                    es.currentY  = es.targetY + formOffsetY;
                    es.currentY += sinf(time * 1.5f + es.gridCol * 0.4f) * 4.0f;
                }
                else if (es.enDive)
                {
                    float speed = slowMult / es.diveDuracion;
                    es.diveT += dt * speed;

                    if (es.diveT >= 1.0f)
                    {
                        es.diveT       = 0;
                        es.enDive      = false;
                        es.enFormacion = false;
                        es.enEntrada   = true;
                        es.entradaT    = 0;
                        es.entradaDuracion = 1.4f;

                        float limIzq2 = G_BORDE_IZQ;
                        float limDer2 = (float)screenWidth - G_BORDE_DER_OFFSET;
                        es.entradaStartX = (float)GetRandomValue((int)limIzq2, (int)limDer2);
                        es.entradaStartY = -60.0f;
                        es.entradaCtrlX  = fmaxf(limIzq2, fminf(limDer2, es.targetX + formOffsetX));
                        es.entradaCtrlY  = 0.0f;
                    }
                    else
                    {
                        es.currentX = BezierX(es.diveT,
                                              es.diveStartX,
                                              es.diveCtrlX,
                                              es.diveEndX);
                        es.currentY = BezierY(es.diveT,
                                              es.diveStartY,
                                              es.diveCtrlY,
                                              es.diveEndY);
                    }
                }

                es.obj.enemy.x = (int)es.currentX - (int)(G_ENEMY_W / 2);
                es.obj.enemy.y = (int)es.currentY - (int)(G_ENEMY_H / 2);

                if (CheckCollisionRecs(HitRect(es.obj.enemy, G_HIT_MARGEN),
                    HitRect(player.player, G_HIT_MARGEN)))
                {
                    player.vidas--;
                    PlaySound(sonidoGameOver);

                    if (player.vidas <= 0)
                    {
                        PlaySound(sonidoGameOver);
                        mostrandoGameOver = true;
                        finalizarPartidaActual("WIN");
                    }
                    else
                    {
                        // Reposicionar jugador
                        player.player.x = screenWidth / 2 - player.player.width / 2;
                        player.player.y = screenHeight - 120;

                        // Limpiar balas enemigas
                        balasEnemigo.clear();
                    }

                    break;
                }
            }

            for (auto& es : enemigos)
            {
                if (!es.vivo) continue;
                if (es.currentY < 0 || es.currentY > screenHeight) continue;

                if ((float)GetRandomValue(0, 10000) / 10000.0f < probDisparo)
                {
                    float balaW = screenWidth  * 0.003f;
                    float balaH = screenHeight * 0.025f;
                    EnemyBullet eb;
                    eb.rect   = { es.currentX - balaW / 2.0f,
                                  es.currentY + G_ENEMY_H / 2,
                                  balaW, balaH };
                    eb.velY   = velBalaEnemiga * slowMult;
                    eb.activa = true;
                    balasEnemigo.push_back(eb);
                }
            }

            for (int i = (int)balasEnemigo.size() - 1; i >= 0; i--)
            {
                balasEnemigo[i].rect.y += balasEnemigo[i].velY * dt;
                if (balasEnemigo[i].rect.y > screenHeight + 20)
                    balasEnemigo.erase(balasEnemigo.begin() + i);
            }

            for (int b = (int)balasJugador.size() - 1; b >= 0; b--)
            {
                for (auto& es : enemigos)
                {
                    if (!es.vivo) continue;
                    if (CheckCollisionRecs(balasJugador[b].bullet,
                                          HitRect(es.obj.enemy, G_HIT_MARGEN)))
                    {
                        es.vivo = false;
                        puntuacion += (es.enDive) ? 160 : 100;
                        balasJugador.erase(balasJugador.begin() + b);
                        b--;
                        break;
                    }
                }
            }

            for (int i = (int)balasEnemigo.size() - 1; i >= 0; i--)
            {
                if (CheckCollisionRecs(balasEnemigo[i].rect,
                    HitRect(player.player, G_HIT_MARGEN)))
                {
                    // Evitar daño múltiple instantáneo
                    if (!player.invencible)
                    {
                        player.vidas--;
                        PlaySound(sonidoGameOver);

                        player.invencible = true;
                        player.tiempoInvencible = 1.5f;

                        if (player.vidas <= 0)
                        {
                            PlaySound(sonidoGameOver);
                            mostrandoGameOver = true;
                            finalizarPartidaActual("WIN");
                        }
                        else
                        {
                            // Reposicionar jugador
                            player.player.x = screenWidth / 2 - player.player.width / 2;
                            player.player.y = screenHeight - 120;

                            // Limpiar balas enemigas
                            balasEnemigo.clear();
                        }
                    }

                    break;
                }
            }

            int vivosEnPantalla = 0;
            for (auto& es : enemigos)
                if (es.vivo) vivosEnPantalla++;

            if (vivosEnPantalla <= G_COLS_POR_FILA[G_FILAS - 1])
                lanzarOleada();
        }

        if (IsKeyPressed(KEY_G) || IsKeyPressed(KEY_ESCAPE))
        {
            PlaySound(sonidoGameOver);
            mostrandoGameOver = true;
            finalizarPartidaActual("WIN");
        }

        BeginDrawing();
        ClearBackground(BLACK);

        float inicioCentroX = G_BORDE_IZQ;
        float anchoCentroJuego = (float)screenWidth - G_BORDE_IZQ - G_BORDE_DER_OFFSET;

        bool fondoNuevoEsLvl = (nivel >=4  || usarFondoAlternativo);

        // Detectar cambio de fondo → arrancar fade
        if (fondoNuevoEsLvl != fondoAnteriorEsLvl)
        {
            fondoAnteriorEsLvl = fondoNuevoEsLvl;
            fadeAlpha          = 0.0f;
            enTransicion       = true;
        }

        // Avanzar el fade
        if (enTransicion)
        {
            fadeAlpha += dt * (1.0f / 1.2f);   // 1.2 segundos de duración
            if (fadeAlpha >= 1.0f)
            {
                fadeAlpha    = 1.0f;
                enTransicion = false;
            }
        }

        Texture2D texturaActual;

        if (nivel >= 2)
        {
            texturaActual = texturaFondoLvl;
        }
        else
        {
            texturaActual = texturaFondoJuego;
        }

        Texture2D texturaVieja = fondoNuevoEsLvl ? texturaFondoJuego : texturaFondoLvl;
        Texture2D texturaNueva = fondoNuevoEsLvl ? texturaFondoLvl   : texturaFondoJuego;

        Rectangle destRect = { inicioCentroX, 0.0f, anchoCentroJuego, (float)screenHeight };

        // Fondo "de salida" — siempre opaco abajo
        DrawTexturePro(
            texturaVieja,
            { 0.0f, 0.0f, (float)texturaVieja.width, (float)texturaVieja.height },
            destRect,
            { 0.0f, 0.0f }, 0.0f, WHITE
        );

        unsigned char alpha = (unsigned char)(fadeAlpha * 255.0f);
        DrawTexturePro(
            texturaNueva,
            { 0.0f, 0.0f, (float)texturaNueva.width, (float)texturaNueva.height },
            destRect,
            { 0.0f, 0.0f }, 0.0f, { 255, 255, 255, alpha }
        );

        float grosorMuro = 8.0f;
        Color magentaArcade = {255, 0, 180, 255};

        DrawLineEx(
            { G_BORDE_IZQ, 0.0f},
            { G_BORDE_DER_OFFSET, (float)screenWidth},
            grosorMuro,
            magentaArcade
            );
        float limiteDerechoX = (float)screenWidth - G_BORDE_DER_OFFSET;
        DrawLineEx(
            { limiteDerechoX, 0.0f },
            { limiteDerechoX, (float)screenHeight },
            grosorMuro,
            magentaArcade
        );
        DrawTexturePro(
            texturaBordeDer,
            { 0.0f, 0.0f, (float)texturaBordeDer.width, (float)texturaBordeDer.height }, // Imagen completa
            { limiteDerechoX, 0.0f, G_BORDE_DER_OFFSET, (float)screenHeight },           // Destino en pantalla
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );

        DrawTexturePro(
            texturaBordeIz,
            { 0.0f, 0.0f, (float)texturaBordeIz.width, (float)texturaBordeIz.height },
            { 0.0f, 0.0f, G_BORDE_IZQ, (float)screenHeight },
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );

        for (int i = 0; i < 120; i++)
            DrawPixel(GetRandomValue(0, screenWidth), GetRandomValue(0, screenHeight), WHITE);

        if (!mostrandoGameOver)
        {
            player.Draw(time);

            for (auto& es : enemigos)
            {
                if (!es.vivo) continue;
                es.obj.enemy.x = (int)es.currentX - (int)(G_ENEMY_W / 2);
                es.obj.enemy.y = (int)es.currentY - (int)(G_ENEMY_H / 2);
                es.obj.Draw();
            }

            for (auto& b  : balasJugador) b.Draw();
            for (auto& eb : balasEnemigo)
            {
                // Color cambia en nivel 4
                Color colorBala  = (nivel >= 4) ? Color{ 50, 150, 255, 255 } : Color{ 220, 30, 30, 255 };
                Color colorBrillo = (nivel >= 4) ? Color{ 180, 230, 255, 180 } : Color{ 255, 120, 120, 180 };

<<<<<<< HEAD
            DrawText(
                TextFormat("SCORE: %06d", puntuacion),
                20, 10, 20, WHITE
            );

            DrawText(
                TextFormat("LEVEL: %d", nivel),
                20, 75, 20, SKYBLUE
            );

            DrawText(
                TextFormat("TOKENS: %d", tokens),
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
=======
                // Borde
                DrawRectangle(
                    eb.rect.x - 2, eb.rect.y - 2,
                    eb.rect.width + 4, eb.rect.height + 4,
                    { 0, 0, 0, 200 }
                );
                // Bala
                DrawRectangle(
                    eb.rect.x, eb.rect.y,
                    eb.rect.width, eb.rect.height,
                    colorBala
                );
                // Brillo
                DrawRectangle(
                    eb.rect.x + 1, eb.rect.y,
                    eb.rect.width - 2, eb.rect.height / 3,
                    colorBrillo
                );
            }
>>>>>>> bbaabc5bd164039619f367d8c39428d5872ce675

            DrawText(TextFormat("SCORE: %06d", puntuacion), 20, 10, 20, WHITE);
            DrawText(TextFormat("LEVEL: %d",   nivel),      20, 75, 20, SKYBLUE);
            DrawText(TextFormat("TOKENS: %d", tokens),
                     screenWidth - 180, 10, 20, YELLOW);
                     
            if (player.slowMode)
            {
                int warnW = MeasureText("!! MODO LENTO - PELIGRO !!", 22);
                DrawText("!! MODO LENTO - PELIGRO !!",
                         screenWidth / 2 - warnW / 2,
                         screenHeight - 40, 22, RED);
            }
        }
        else
        {
            const char* msg   = "GAME OVER";
            int         ancho = MeasureText(msg, 50);
            DrawText(msg, screenWidth/2 - ancho/2, screenHeight/2 - 80, 50, RED);

            std::string scoreText = "PUNTUACION FINAL: " + std::to_string(puntuacion);
            int anchoScore = MeasureText(scoreText.c_str(), 25);
            DrawText(scoreText.c_str(),
                     screenWidth/2 - anchoScore/2, screenHeight/2 - 20, 25, WHITE);

            std::string nivelText = "NIVEL ALCANZADO: " + std::to_string(nivel);
            int anchoNivel = MeasureText(nivelText.c_str(), 20);
            DrawText(nivelText.c_str(),
                     screenWidth/2 - anchoNivel/2, screenHeight/2 + 20, 20, SKYBLUE);

            DrawText("PRESIONA [ENTER] PARA VOLVER",
                     screenWidth/2 - 250, screenHeight/2 + 60, 20, YELLOW);

            if (IsKeyPressed(KEY_ENTER)) volverAlMenu = true;
        }

        EndDrawing();

    }
    StopMusicStream(musicaFondo);
    PlayMusicStream(musicaMenu);

    SetWindowTitle("SPACE INVADERS - MENU CLASSIC");
}