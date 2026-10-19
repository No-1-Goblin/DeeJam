#pragma once

#include "Level.h"
#include "GameState.h"
#include "Font.h"
#include "TextDisplay.h"
#include "Tilemap.h"

#include "forest_tiles.h"
#include "night_sky.h"
#include "font16x16.h"
#include "newspaper.h"

class WinLevel : public Level {
    public:
        WinLevel(LevelHandler* levelHandler, GameState* state);
        ~WinLevel();
        void load() override;
        void unload() override;
        void handleInput(InputHandler &input) override {};
        void update(int frame) override;
        void renderTopScreen() override;
        void renderBottomScreen() override;
    protected:
        GameState* gameState;
        Tilemap topScreenMap;
        Tilemap bottomScreenMap;
        int fadeLevel = 31;
};