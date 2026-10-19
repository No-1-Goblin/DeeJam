#pragma once

#include "Sprite.h"
#include "Tilemap.h"
#include "InputHandler.h"
#include "BoundingBox.h"
#include "RevealableTilemap.h"
#include "JuteManager.h"
#include "GameState.h"

// GRIT auto generated include so will show error
#include "player_sprite.h"

class Player : public Sprite {
    public:
        Player();
        ~Player();
        void load(Tilemap* tilemap, JuteManager* jManager, GameState* state);
        void handleInput(InputHandler& inputHandler);
        bool update();
        void unload();
        void damage(int damage) {if (immunityFrames == 0) {health -= (damage - gameState->armourUpgrades * 3); immunityFrames = 60;}};
        BoundingBox* getCollisionBox() {return &collisionBox;};
        int getHealth() {return health;};
    protected:
        std::vector<glImage> playerTexture;
        int textureID = -1;
        Tilemap* levelMap;
        JuteManager* juteManager;
        int speed248 = 384;
        Vector2i moveVector;
        BoundingBox collisionBox;
        void handleMovement();
        void revealTiles();
        void checkForJute();
        int health = 50;
        int immunityFrames = 60;
        GameState* gameState;
};