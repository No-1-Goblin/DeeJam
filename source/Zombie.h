#pragma once

#include "Sprite.h"
#include "Tilemap.h"
#include "BoundingBox.h"
#include "Player.h"
#include <math.h>

class Zombie : public Sprite {
    public:
        Zombie();
        ~Zombie();
        void load(glImage* zombieTexture);
        bool update(Tilemap* levelMap, Player* player);
        void render(Camera &camera);
        void damage(int damage) {health -= damage;};
        void makeStupid() {strength = 0; aggroRange = 0; deaggroRange = 0; angle = 16000;};
        BoundingBox* getCollisionBox() {return &collisionBox;};
    protected:
        int angle = 0;
        BoundingBox collisionBox;
        int speed248 = 128;
        int bounceTimer = 0;
        Vector2i bounceVector;
        int bounceSpeed248 = 256;
        int aggroRange = (3 * 16);
        int deaggroRange = (6 * 16);
        int health = 100;
        int strength = 30;
        bool aggressive = false;
};