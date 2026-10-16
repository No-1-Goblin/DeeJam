#pragma once

#include "Sprite.h"
#include "Tilemap.h"
#include "InputHandler.h"

// GRIT auto generated include so will show error
#include "penguin.h"

class Player : public Sprite {
    public:
        Player();
        ~Player();
        void load(Tilemap* tilemap);
        void handleInput(InputHandler& inputHandler);
        void update();
        void unload();

    protected:
        glImage playerTexture;
        int textureID = -1;
        Tilemap* levelMap;
        int speed248 = 384;
        Vector2i moveVector;
};