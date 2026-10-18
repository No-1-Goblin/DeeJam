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
        bool update();
        void unload();
        void damage(int damage) {if (immunityFrames == 0) {health -= damage; immunityFrames = 60;}};
        BoundingBox* getCollisionBox() {return &collisionBox;};
        int getHealth() {return health;};
    protected:
        std::vector<glImage> playerTexture;
        int textureID = -1;
        Tilemap* levelMap;
        int speed248 = 384;
        Vector2i moveVector;
        BoundingBox collisionBox;
        void handleMovement();
        void revealTiles();
        void handleCollision();
        int health = 100;
        int immunityFrames = 60;
};