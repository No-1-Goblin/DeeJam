#pragma once

#include "GameState.h"
#include "InputHandler.h"
#include <gl2d.h>
#include "TextDisplay.h"

class Shop {
    public:
        Shop() {};
        ~Shop() {};
        void load(GameState* state, Font* font);
        void unload();
        bool handleInput(InputHandler &inputHandler);
        void render();
    protected:
        Font* font16x;
        GameState* gameState;
        TextDisplay armour;
        TextDisplay damage;
        TextDisplay medkit;
        TextDisplay newspaper;
        TextDisplay tutorial;

        int armourCost = 10;
        int damageCost = 10;
        int medkitCost = 20;
        int newspaperCost = 150;
        bool isTutorial = false;
        bool boughtMedkit = false;
};