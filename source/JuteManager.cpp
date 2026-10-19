#include "JuteManager.h"

JuteManager::JuteManager() {

}

JuteManager::~JuteManager() {

}

void JuteManager::load() {
    textureID = glLoadTileSet(&juteTexture, 8, 8, 8, 8, GL_RGB256, TEXTURE_SIZE_8, TEXTURE_SIZE_8, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, jute_spritePalLen, (u16*)jute_spritePal, (u8*)jute_spriteBitmap);
}

void JuteManager::unload() {
    if (textureID != -1) {
        glDeleteTextures(1, &textureID);
    }
    textureID = -1;
    spawnedJute.clear();
}

void JuteManager::render(Camera& camera) {
    for (int i = 0; i < spawnedJute.size(); i++) {
        spawnedJute[i].render(camera);
    }
}

void JuteManager::spawnJute(Vector2i spawnPos) {
    Jute newJute;
    newJute.setPositionRaw(spawnPos + Vector2i(4, 4));
    newJute.load(&juteTexture);
    spawnedJute.push_back(newJute);
}