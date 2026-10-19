#pragma once

#include "Jute.h"
#include <vector>

#include "jute_sprite.h"

class JuteManager {
    public:
        JuteManager();
        ~JuteManager();
        void load();
        void unload();
        void render(Camera &camera);
        void spawnJute(Vector2i spawnPos);
        std::vector<Jute>* getSpawnedJute() {return &spawnedJute;};
    protected:
        std::vector<Jute> spawnedJute;
        int textureID = -1;
        glImage juteTexture;
};