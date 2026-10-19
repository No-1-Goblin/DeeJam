#pragma once

#include "Zombie.h"
#include "Player.h"
#include "JuteManager.h"

#include "zombie_sprite.h"

class ZombieManager {
    public:
        ZombieManager();
        ~ZombieManager();
        void load(Player* player, Tilemap* levelMap, JuteManager* juteManager);
        void unload();
        void update();
        void render(Camera &camera);
        std::vector<Zombie>* getSpawnedZombies() {return &spawnedZombies;};
        void setZombieCount(int count);
        void spawnZombie(Vector2i spawnPoint);

    protected:
        Player* player;
        Tilemap* levelMap;
        JuteManager* juteManager;
        int textureID = -1;
        glImage zombieTexture;
        std::vector<Zombie> spawnedZombies;
        int zombieCount = 0;
        void spawnZombies();
};