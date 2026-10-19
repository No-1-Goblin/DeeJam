#include "JamManager.h"

JamManager::JamManager() {

}

JamManager::~JamManager() {

}

void JamManager::load(Player* player, Tilemap* levelMap, ZombieManager* zombieManager, GameState* state) {
    this->player = player;
    this->levelMap = levelMap;
    this->zombieManager = zombieManager;
    gameState = state;
    textureID = glLoadTileSet(&jamTexture, 8, 8, 8, 8, GL_RGB256, TEXTURE_SIZE_8, TEXTURE_SIZE_8, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, jam_spritePalLen, (u16*)jam_spritePal, (u8*)jam_spriteBitmap);
}

void JamManager::unload() {
    if (textureID != -1) {
        glDeleteTextures(1, &textureID);
    }
    textureID = -1;
    spawnedJams.clear();
}

void JamManager::handleInput(InputHandler &inputHandler) {
    if (inputHandler.touchPressed()) {
        Jam newJam;
        newJam.load(&jamTexture, gameState);
        newJam.setPositionRaw(player->getPositionRaw() + Vector2i(player->getCollisionBox()->width / 4, player->getCollisionBox()->height / 4));
        newJam.setDirection(inputHandler.getTouchPosition() - Vector2i(128, 96));
        spawnedJams.push_back(newJam);
    }
}

void JamManager::update() {
    for (int i = 0; i < spawnedJams.size(); i++) {
        if (spawnedJams[i].update(levelMap, zombieManager)) {
            spawnedJams.erase(spawnedJams.begin() + i);
            i--;
        }
    }
}

void JamManager::render(Camera &camera) {
    for (int i = 0; i < spawnedJams.size(); i++) {
        spawnedJams[i].render(camera);
    }
}