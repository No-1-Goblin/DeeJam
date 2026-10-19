#pragma once

#include "Sprite.h"
#include "Tilemap.h"
#include "ZombieManager.h"
#include <cmath>

class Jam : public Sprite {
    public:
        Jam();
        ~Jam();
        void load(glImage* jamTexture, GameState* gameState);
        bool update(Tilemap* levelMap, ZombieManager* zombieManager);
        void setDirection(Vector2i direction);
        void render(Camera &camera);
    protected:
        s32 angle;
        s32 rotateSpeed = INT32_MAX / 60;
        Vector2i velocity;
        int speed248 = 512;
        BoundingBox collisionBox;
        int damage = 30;
        int lifetime = 120;
};