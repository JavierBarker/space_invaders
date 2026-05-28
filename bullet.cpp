#include "./headers/bullet.h"

Bullet::Bullet(float x, float y)
{
    bullet.x = x;
    bullet.y = y;

    bullet.width = 6;
    bullet.height = 20;

    speed = 10.0f;
}

void Bullet::Update()
{
    bullet.y -= speed;
}

void Bullet::Draw()
{
    DrawRectangle(
       bullet.x - 2,
       bullet.y - 2,
       bullet.width  + 4,
       bullet.height + 4,
       { 0, 0, 0, 200 }
   );
    // Bala real
    DrawRectangle(
        bullet.x, bullet.y,
        bullet.width, bullet.height,
        WHITE
    );
    // Brillo central
    DrawRectangle(
        bullet.x + 1, bullet.y + 2,
        bullet.width - 2, bullet.height / 2,
        { 180, 220, 255, 180 }
    );
}