#include "GameplayLevel.h"

GameplayLevel::GameplayLevel(LevelHandler* levelHandler) : Level(levelHandler) {

}

GameplayLevel::~GameplayLevel() {

}

void GameplayLevel::load() {
    topScreenMap.loadData("in_game_top_screen", (u16*)icePal, (u8*)iceBitmap);
    bottomScreenMap.loadData("level_10", (u16*)level_tilesPal, (u8*)level_tilesBitmap);
    player.load(&bottomScreenMap);
    player.setPositionRaw(Vector2i(16 * 7, 16 * 5));
    jamManager.load(&player, &bottomScreenMap, &zombieManager);
    zombieManager.load(&player, &bottomScreenMap);
    camera.setFollowBox(player.getCollisionBox());
}

void GameplayLevel::unload() {
    topScreenMap.unloadData();
    bottomScreenMap.unloadData();
    jamManager.unload();
    zombieManager.unload();
    player.unload();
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
}

void GameplayLevel::renderTopScreen() {
    topScreenMap.render();
}

void GameplayLevel::renderBottomScreen() {
    bottomScreenMap.render(camera);
    jamManager.render(camera);
    zombieManager.render(camera);
    player.render(camera);
    bottomScreenMap.renderDarkness(camera);
}