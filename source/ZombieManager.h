#pragma once

#include "Zombie.h"
#include "Player.h"

#include "zombie_sprite.h"

class ZombieManager {
    public:
        ZombieManager();
        ~ZombieManager();
        void load(Player* player, Tilemap* levelMap);
        void unload();
        void update();
        void render(Camera &camera);
        std::vector<Zombie>* getSpawnedZombies() {return &spawnedZombies;};

    protected:
        Player* player;
        Tilemap* levelMap;
        int textureID = -1;
        glImage zombieTexture;
        std::vector<Zombie> spawnedZombies;
};