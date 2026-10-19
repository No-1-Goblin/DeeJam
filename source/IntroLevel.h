#pragma once

#include "Level.h"
#include "GameState.h"
#include "Font.h"
#include "TextDisplay.h"
#include "Tilemap.h"

#include "forest_tiles.h"
#include "night_sky.h"
#include "font16x16.h"

class IntroLevel : public Level {
    public:
        IntroLevel(LevelHandler* levelHandler, GameState* state);
        ~IntroLevel();
        void load() override;
        void unload() override;
        void handleInput(InputHandler &input) override {};
        void update(int frame) override;
        void renderTopScreen() override;
        void renderBottomScreen() override;
    protected:
        GameState* gameState;
        Tilemap topScreenMap;
        int frameCounter = 0;
        int fadeLevel = 31;
        int fadeDirection = -1;
        Font font16x;
        TextDisplay whatATerrible;
        TextDisplay nightmare;
        TextDisplay timeToGet;
        TextDisplay myNewspaper;
};