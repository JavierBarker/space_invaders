#pragma once

#include "raylib.h"

class Bullet
{
public:

    Rectangle bullet;

    float speed;

    Bullet(float x, float y);

    void Update();

    void Draw();
};