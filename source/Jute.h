#pragma once

#include "Sprite.h"

class Jute : public Sprite {
    public:
        Jute();
        ~Jute();
        void load(glImage* juteTexture);
        int getQuantity() {return quantity;};
        BoundingBox* getCollisionBox() {return &collisionBox;};
    protected:
        int quantity = 1;
        BoundingBox collisionBox;
};