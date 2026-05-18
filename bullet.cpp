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
        bullet.x,
        bullet.y,
        bullet.width,
        bullet.height,
        WHITE
    );
}