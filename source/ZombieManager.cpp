#include "ZombieManager.h"

ZombieManager::ZombieManager() {

}

ZombieManager::~ZombieManager() {

}

void ZombieManager::load(Player* player, Tilemap* levelMap) {
    this->player = player;
    this->levelMap = levelMap;
    textureID = glLoadTileSet(&zombieTexture, 16, 16, 16, 16, GL_RGB256, TEXTURE_SIZE_16, TEXTURE_SIZE_16, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, zombie_spritePalLen, (u16*)zombie_spritePal, (u8*)zombie_spriteBitmap);
    for (int i = 0; i < 100; i++) {
    Zombie newZombie;
    newZombie.load(&zombieTexture);
    newZombie.setPositionRaw(Vector2i(rand() % (16 * levelMap->mapSizeX), rand() % (16 * levelMap->mapSizeY)));
    spawnedZombies.push_back(newZombie);
    }
}

void ZombieManager::unload() {
    if (textureID != -1) {
        glDeleteTextures(1, &textureID);
    }
    textureID = -1;
}

void ZombieManager::update() {
    for (int i = 0; i < spawnedZombies.size(); i++) {
        if (spawnedZombies[i].update(levelMap, player)) {
            spawnedZombies.erase(spawnedZombies.begin() + i);
            i--;
        }
    }
}

void ZombieManager::render(Camera &camera) {
    for (int i = 0; i < spawnedZombies.size(); i++) {
        spawnedZombies[i].render(camera);
    }
}