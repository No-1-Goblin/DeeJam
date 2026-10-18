#pragma once

#include "Sprite.h"
#include "Tilemap.h"
#include "InputHandler.h"
#include "BoundingBox.h"
#include "RevealableTilemap.h"

// GRIT auto generated include so will show error
#include "player_sprite.h"

class Player : public Sprite {
    public:
        Player();
        ~Player();
        void load(Tilemap* tilemap);
        void handleInput(InputHandler& inputHandler);
        void update();
        void unload();
        BoundingBox* getCollisionBox() {return &collisionBox;};

    protected:
        glImage playerTexture;
        int textureID = -1;
        Tilemap* levelMap;
        int speed248 = 384;
        Vector2i moveVector;
        BoundingBox collisionBox;
        void handleMovement();
        void revealTiles();
        void handleCollision();
};