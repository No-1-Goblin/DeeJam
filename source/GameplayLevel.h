#pragma once

#include "Level.h"
#include "Tilemap.h"
#include "Sprite.h"
#include "Player.h"
#include "Camera.h"
#include "RevealableTilemap.h"
#include "JamManager.h"
#include "ZombieManager.h"
#include "TextDisplay.h"
#include "Font.h"

// GRIT generated files
// Will show as error because they're generated at compile time
#include "forest_tiles.h"
#include "night_sky.h"
#include "heart_sprite.h"
#include "font16x16.h"

class GameplayLevel : public Level {
    public:
        GameplayLevel(LevelHandler* levelHandler);
        ~GameplayLevel();
        void load() override;
        void unload() override;
        void handleInput(InputHandler &input) override;
        void update(int frame) override;
        void renderTopScreen() override;
        void renderBottomScreen() override;
    protected:
        Player player;
        Tilemap topScreenMap;
        RevealableTilemap bottomScreenMap;
        Camera camera;
        JamManager jamManager;
        ZombieManager zombieManager;
        Sprite heartSprite;
        glImage heartTexture;
        int heartTextureID = -1;
        TextDisplay healthDisplay;
        Font font16x;
};