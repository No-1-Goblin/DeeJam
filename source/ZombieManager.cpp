#include "ZombieManager.h"

ZombieManager::ZombieManager() {

}

ZombieManager::~ZombieManager() {

}

void ZombieManager::load(Player* player, Tilemap* levelMap, JuteManager* juteManager) {
    this->player = player;
    this->levelMap = levelMap;
    this->juteManager = juteManager;
    textureID = glLoadTileSet(&zombieTexture, 16, 16, 16, 16, GL_RGB256, TEXTURE_SIZE_16, TEXTURE_SIZE_16, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, zombie_spritePalLen, (u16*)zombie_spritePal, (u8*)zombie_spriteBitmap);
}

void ZombieManager::unload() {
    if (textureID != -1) {
        glDeleteTextures(1, &textureID);
    }
    textureID = -1;
    spawnedZombies.clear();
}

void ZombieManager::update() {
    for (int i = 0; i < spawnedZombies.size(); i++) {
        if (spawnedZombies[i].update(levelMap, player)) {
            if (rand() % 2)
                juteManager->spawnJute(spawnedZombies[i].getPositionRaw());
            spawnedZombies.erase(spawnedZombies.begin() + i);
            i--;
        }
    }
    spawnZombies();
}

void ZombieManager::render(Camera &camera) {
    for (int i = 0; i < spawnedZombies.size(); i++) {
        spawnedZombies[i].render(camera);
    }
}

void ZombieManager::setZombieCount(int count) {
    zombieCount = count;
    if (spawnedZombies.size() > zombieCount) {
        spawnedZombies.resize(zombieCount);
    }
}

void ZombieManager::spawnZombies() {
    while (spawnedZombies.size() < zombieCount) {
        Vector2i spawnPos = Vector2i(rand() % levelMap->mapSizeX, rand() % levelMap->mapSizeY);
        if (!levelMap->checkCollisionAtTile(spawnPos) && levelMap->tiles[spawnPos.y][spawnPos.x] != 61) {
            spawnZombie(spawnPos * levelMap->tileSizeX);
        }
    }
}

void ZombieManager::spawnZombie(Vector2i spawnPos) {
    Zombie newZombie;
    newZombie.load(&zombieTexture);
    newZombie.setPositionRaw(spawnPos);
    spawnedZombies.push_back(newZombie);
}