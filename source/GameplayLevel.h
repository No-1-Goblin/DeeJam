#pragma once

#include "Level.h"
#include "Tilemap.h"
#include "Sprite.h"
#include "Player.h"
#include "Camera.h"
#include "RevealableTilemap.h"
#include "JamManager.h"
#include "ZombieManager.h"

// GRIT generated files
// Will show as error because they're generated at compile time
#include "level_tiles.h"
#include "ice.h"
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
};