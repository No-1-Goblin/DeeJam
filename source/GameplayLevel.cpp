#include "GameplayLevel.h"

GameplayLevel::GameplayLevel(LevelHandler* levelHandler) : Level(levelHandler) {

}

GameplayLevel::~GameplayLevel() {

}

void GameplayLevel::load() {
    topScreenMap.loadData("in_game_top_screen", (u16*)night_skyPal, (u8*)night_skyBitmap);
    bottomScreenMap.loadData("level_1", (u16*)forest_tilesPal, (u8*)forest_tilesBitmap);
    player.load(&bottomScreenMap);
    player.setPositionRaw(Vector2i(16 * 16, 16 * 16));
    jamManager.load(&player, &bottomScreenMap, &zombieManager);
    zombieManager.load(&player, &bottomScreenMap);
    camera.setFollowBox(player.getCollisionBox());
    heartTextureID = glLoadTileSet(&heartTexture, 32, 32, 32, 32, GL_RGB256, TEXTURE_SIZE_32, TEXTURE_SIZE_32, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, zombie_spritePalLen, (u16*)heart_spritePal, (u8*)heart_spriteBitmap);
    heartSprite.setTexture(&heartTexture);
    heartSprite.setPositionRaw(Vector2i(0, 0));
    font16x.load(64, 8, 8, 16, 16, font16x16PalLen, (u16*)font16x16Pal, (u8*)font16x16Bitmap);
    healthDisplay.setFont(&font16x);
    healthDisplay.setPosition(Vector2i(32, 8));
    healthDisplay.setText("100");
}

void GameplayLevel::unload() {
    topScreenMap.unloadData();
    bottomScreenMap.unloadData();
    jamManager.unload();
    zombieManager.unload();
    player.unload();
    if (heartTextureID != -1) {
        glDeleteTextures(1, &heartTextureID);
    }
    heartTextureID = -1;
    font16x.unload();
}

void GameplayLevel::handleInput(InputHandler &input) {
    player.handleInput(input);
    jamManager.handleInput(input);
}

void GameplayLevel::update(int frame) {
    if (!player.update())
        levelHandler->loadLevel(new GameplayLevel(levelHandler));
    jamManager.update();
    zombieManager.update();
    camera.updateRenderBounds();
    healthDisplay.setText(std::to_string(player.getHealth()));
}

void GameplayLevel::renderTopScreen() {
    topScreenMap.render();
    heartSprite.render();
    healthDisplay.render();
}

void GameplayLevel::renderBottomScreen() {
    bottomScreenMap.render(camera);
    jamManager.render(camera);
    zombieManager.render(camera);
    player.render(camera);
    bottomScreenMap.renderDarkness(camera);
}