#pragma once

#include "Jam.h"
#include <vector>
#include "InputHandler.h"
#include "Player.h"
#include "ZombieManager.h"

#include "jam_sprite.h"

class JamManager {
    public:
        JamManager();
        ~JamManager();
        void load(Player* player, Tilemap* levelMap, ZombieManager* zombieManager, GameState* state);
        void unload();
        void handleInput(InputHandler &inputHandler);
        void update();
        void render(Camera &camera);

    protected:
        Player* player;
        Tilemap* levelMap;
        GameState* gameState;
        ZombieManager* zombieManager;
        int textureID = -1;
        glImage jamTexture;
        std::vector<Jam> spawnedJams;
};