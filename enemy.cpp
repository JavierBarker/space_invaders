// ===============================
// enemy.cpp  —  Pixel Art Edition
// ===============================

#include "./headers/enemy.h"

Enemy::Enemy(float x, float y, int enemyType)
{
    enemy.width  = 40;
    enemy.height = 32;
    enemy.x      = x;
    enemy.y      = y;

    targetX = x;
    targetY = y;
    speed   = 2.0f;
    type    = enemyType;

    formationComplete = false;
    animOffset        = GetRandomValue(0, 100);
    shootTimer        = GetRandomValue(1, 5);
}

void Enemy::Update()
{
    // El movimiento lo maneja EnemyState en SpaceInvaders.cpp
}

// ===============================
// HELPER — dibuja un pixel (bloque) escalado
// ===============================
static void Px(float ox, float oy, float x, float y, int s, Color c)
{
    DrawRectangle((int)(ox + x * s), (int)(oy + y * s), s, s, c);
}

// ===============================
// DRAW
// ===============================
void Enemy::Draw()
{
    bool A = ((int)(GetTime() * 6 + animOffset) % 2 == 0);

    float ox = enemy.x;
    float oy = enemy.y;
    int   S  = 4;

    // ===============================
    // TIPO 0 — Líder (fila 0)
    // Magenta — cabeza grande con cuernos
    // ===============================
    if (type == 0)
    {
        Color C1 = { 255,  50, 220, 255 };
        Color C2 = { 200,   0, 160, 255 };
        Color CW = { 255, 255, 255, 255 };
        Color CB = {   0,   0,   0, 255 };

        if (A) {
            Px(ox,oy, 2,0,S,C1); Px(ox,oy, 7,0,S,C1);
            Px(ox,oy, 3,1,S,C1); Px(ox,oy, 6,1,S,C1);
        } else {
            Px(ox,oy, 3,0,S,C1); Px(ox,oy, 6,0,S,C1);
        }

        for(int px=2;px<=7;px++) Px(ox,oy,px,2,S,C1);
        Px(ox,oy,1,3,S,C1); Px(ox,oy,8,3,S,C1);
        for(int px=2;px<=7;px++) Px(ox,oy,px,3,S, (px==3||px==6)?CW:C1);
        Px(ox,oy,3,3,S,CW); Px(ox,oy,6,3,S,CW);
        Px(ox,oy,3,4,S,CB); Px(ox,oy,6,4,S,CB);

        for(int px=0;px<=9;px++) Px(ox,oy,px,4,S,C1);

        if (A) {
            Px(ox,oy,0,5,S,C1); Px(ox,oy,2,5,S,C1);
            for(int px=3;px<=6;px++) Px(ox,oy,px,5,S,C1);
            Px(ox,oy,7,5,S,C1); Px(ox,oy,9,5,S,C1);
            Px(ox,oy,0,6,S,C2); Px(ox,oy,1,6,S,C2);
            Px(ox,oy,8,6,S,C2); Px(ox,oy,9,6,S,C2);
        } else {
            Px(ox,oy,0,5,S,C1);
            for(int px=2;px<=7;px++) Px(ox,oy,px,5,S,C1);
            Px(ox,oy,9,5,S,C1);
            Px(ox,oy,1,6,S,C2); Px(ox,oy,2,6,S,C2);
            Px(ox,oy,7,6,S,C2); Px(ox,oy,8,6,S,C2);
        }

        Px(ox,oy,3,6,S,C2); Px(ox,oy,4,6,S,C2);
        Px(ox,oy,5,6,S,C2); Px(ox,oy,6,6,S,C2);
        Px(ox,oy,3,7,S,C1); Px(ox,oy,6,7,S,C1);
    }

    // ===============================
    // TIPO 1 — Escolta (fila 1)
    // Cyan — forma clásica con ojos grandes
    // ===============================
    else if (type == 1)
    {
        Color C1 = {  20, 230, 230, 255 };
        Color C2 = {   0, 150, 150, 255 };
        Color CW = { 255, 255, 255, 255 };
        Color CB = {   0,   0,   0, 255 };

        for(int px=3;px<=6;px++) Px(ox,oy,px,0,S,C1);
        for(int px=1;px<=8;px++) Px(ox,oy,px,1,S,C1);

        Px(ox,oy,0,2,S,C1); Px(ox,oy,9,2,S,C1);
        for(int px=1;px<=8;px++) Px(ox,oy,px,2,S, (px==2||px==7)?CW:C1);
        Px(ox,oy,2,2,S,CW); Px(ox,oy,7,2,S,CW);
        Px(ox,oy,3,2,S,CB); Px(ox,oy,6,2,S,CB);

        for(int px=0;px<=9;px++) Px(ox,oy,px,3,S,C1);

        if (A) {
            Px(ox,oy,0,4,S,C1);
            Px(ox,oy,2,4,S,C1); Px(ox,oy,3,4,S,C1);
            Px(ox,oy,6,4,S,C1); Px(ox,oy,7,4,S,C1);
            Px(ox,oy,9,4,S,C1);
            Px(ox,oy,2,5,S,C2); Px(ox,oy,7,5,S,C2);
            Px(ox,oy,1,6,S,C2); Px(ox,oy,8,6,S,C2);
        } else {
            Px(ox,oy,0,4,S,C2);
            Px(ox,oy,2,4,S,C1); Px(ox,oy,3,4,S,C1);
            Px(ox,oy,6,4,S,C1); Px(ox,oy,7,4,S,C1);
            Px(ox,oy,9,4,S,C2);
            Px(ox,oy,3,5,S,C2); Px(ox,oy,6,5,S,C2);
            Px(ox,oy,2,6,S,C2); Px(ox,oy,7,6,S,C2);
        }
    }

    // ===============================
    // TIPO 2 — Naranja (fila 2)
    // Forma de araña/cangrejo con patas anchas
    // ===============================
    else if (type == 2)
    {
        Color C1 = { 255, 140,   0, 255 }; // naranja brillante
        Color C2 = { 180,  80,   0, 255 }; // naranja oscuro
        Color CW = { 255, 255, 255, 255 };
        Color CB = {   0,   0,   0, 255 };

        // Antenas
        if (A) {
            Px(ox,oy,1,0,S,C1); Px(ox,oy,8,0,S,C1);
            Px(ox,oy,2,1,S,C1); Px(ox,oy,7,1,S,C1);
        } else {
            Px(ox,oy,2,0,S,C1); Px(ox,oy,7,0,S,C1);
            Px(ox,oy,1,1,S,C1); Px(ox,oy,8,1,S,C1);
        }

        // Cabeza fila 2
        for(int px=2;px<=7;px++) Px(ox,oy,px,2,S,C1);

        // Fila 3 con ojos
        for(int px=1;px<=8;px++) Px(ox,oy,px,3,S,C1);
        Px(ox,oy,2,3,S,CW); Px(ox,oy,7,3,S,CW); // ojos
        Px(ox,oy,2,3,S,CB); Px(ox,oy,7,3,S,CB); // pupilas
        Px(ox,oy,2,3,S,CW); Px(ox,oy,7,3,S,CW);

        // Cuerpo fila 4
        for(int px=0;px<=9;px++) Px(ox,oy,px,4,S,C1);

        // Patron de tablero en cuerpo
        Px(ox,oy,1,4,S,C2); Px(ox,oy,3,4,S,C2);
        Px(ox,oy,5,4,S,C2); Px(ox,oy,7,4,S,C2);

        // Fila 5
        for(int px=0;px<=9;px++) Px(ox,oy,px,5,S,C1);
        Px(ox,oy,0,5,S,C2); Px(ox,oy,2,5,S,C2);
        Px(ox,oy,4,5,S,C2); Px(ox,oy,6,5,S,C2);
        Px(ox,oy,8,5,S,C2);

        // Patas fila 6 (animadas)
        if (A) {
            Px(ox,oy,0,6,S,C2); Px(ox,oy,1,6,S,C2);
            Px(ox,oy,4,6,S,C2); Px(ox,oy,5,6,S,C2);
            Px(ox,oy,8,6,S,C2); Px(ox,oy,9,6,S,C2);
        } else {
            Px(ox,oy,1,6,S,C2); Px(ox,oy,2,6,S,C2);
            Px(ox,oy,3,6,S,C2); Px(ox,oy,6,6,S,C2);
            Px(ox,oy,7,6,S,C2); Px(ox,oy,8,6,S,C2);
        }
    }

    // ===============================
    // TIPO 3 — Azul (fila 3)
    // Forma de calamar con tentáculos
    // ===============================
    else if (type == 3)
    {
        Color C1 = {  30, 144, 255, 255 }; // azul brillante
        Color C2 = {   0,  80, 180, 255 }; // azul oscuro
        Color CW = { 255, 255, 255, 255 };
        Color CB = {   0,   0,   0, 255 };

        // Cabeza redondeada
        for(int px=3;px<=6;px++) Px(ox,oy,px,0,S,C1);
        for(int px=2;px<=7;px++) Px(ox,oy,px,1,S,C1);

        // Fila 2 con ojos
        for(int px=1;px<=8;px++) Px(ox,oy,px,2,S,C1);
        Px(ox,oy,2,2,S,CW); Px(ox,oy,7,2,S,CW);
        Px(ox,oy,3,2,S,CB); Px(ox,oy,6,2,S,CB);

        // Cuerpo ancho fila 3-4
        for(int px=0;px<=9;px++) Px(ox,oy,px,3,S,C1);
        for(int px=1;px<=8;px++) Px(ox,oy,px,4,S,C1);

        // Detalle cuerpo
        Px(ox,oy,3,3,S,C2); Px(ox,oy,4,3,S,C2);
        Px(ox,oy,5,3,S,C2); Px(ox,oy,6,3,S,C2);

        // Tentáculos fila 5-6 (animados)
        if (A) {
            Px(ox,oy,1,5,S,C1); Px(ox,oy,3,5,S,C1);
            Px(ox,oy,6,5,S,C1); Px(ox,oy,8,5,S,C1);
            Px(ox,oy,0,6,S,C2); Px(ox,oy,2,6,S,C2);
            Px(ox,oy,7,6,S,C2); Px(ox,oy,9,6,S,C2);
        } else {
            Px(ox,oy,2,5,S,C1); Px(ox,oy,4,5,S,C1);
            Px(ox,oy,5,5,S,C1); Px(ox,oy,7,5,S,C1);
            Px(ox,oy,1,6,S,C2); Px(ox,oy,3,6,S,C2);
            Px(ox,oy,6,6,S,C2); Px(ox,oy,8,6,S,C2);
        }
    }

    // ===============================
    // TIPO 4 — Verde (fila 4)
    // Forma compacta con cuernos laterales
    // ===============================
    else
    {
        Color C1 = {  50, 205,  50, 255 }; // verde brillante
        Color C2 = {   0, 120,   0, 255 }; // verde oscuro
        Color CW = { 255, 255, 255, 255 };
        Color CB = {   0,   0,   0, 255 };

        // Cuernos laterales (animados)
        if (A) {
            Px(ox,oy,0,1,S,C1); Px(ox,oy,9,1,S,C1);
            Px(ox,oy,0,2,S,C1); Px(ox,oy,9,2,S,C1);
        } else {
            Px(ox,oy,0,2,S,C1); Px(ox,oy,9,2,S,C1);
            Px(ox,oy,0,3,S,C1); Px(ox,oy,9,3,S,C1);
        }

        // Cabeza fila 1-2
        for(int px=3;px<=6;px++) Px(ox,oy,px,1,S,C1);
        for(int px=2;px<=7;px++) Px(ox,oy,px,2,S,C1);

        // Fila 3 con ojos
        for(int px=1;px<=8;px++) Px(ox,oy,px,3,S,C1);
        Px(ox,oy,3,3,S,CW); Px(ox,oy,6,3,S,CW);
        Px(ox,oy,3,3,S,CB); Px(ox,oy,6,3,S,CB);
        Px(ox,oy,3,3,S,CW); Px(ox,oy,6,3,S,CW);

        // Cuerpo fila 4
        for(int px=0;px<=9;px++) Px(ox,oy,px,4,S,C1);
        Px(ox,oy,2,4,S,C2); Px(ox,oy,4,4,S,C2);
        Px(ox,oy,5,4,S,C2); Px(ox,oy,7,4,S,C2);

        // Patas fila 5-6 (animadas)
        if (A) {
            Px(ox,oy,1,5,S,C2); Px(ox,oy,4,5,S,C2);
            Px(ox,oy,5,5,S,C2); Px(ox,oy,8,5,S,C2);
            Px(ox,oy,2,6,S,C2); Px(ox,oy,7,6,S,C2);
        } else {
            Px(ox,oy,0,5,S,C2); Px(ox,oy,3,5,S,C2);
            Px(ox,oy,6,5,S,C2); Px(ox,oy,9,5,S,C2);
            Px(ox,oy,1,6,S,C2); Px(ox,oy,8,6,S,C2);
        }
    }
}