#pragma once

#include "Jam.h"
#include <vector>
#include "InputHandler.h"
#include "Player.h"

#include "jam_sprite.h"

class JamManager {
    public:
        JamManager();
        ~JamManager();
        void load(Player* player, Tilemap* levelMap);
        void handleInput(InputHandler &inputHandler);
        void update();
        void render(Camera &camera);

    protected:
        Player* player;
        Tilemap* levelMap;
        int textureID;
        glImage jamTexture;
        std::vector<Jam> spawnedJams;
};