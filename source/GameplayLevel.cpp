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
    jamManager.load(&player, &bottomScreenMap);
    camera.setFollowBox(player.getCollisionBox());
}

void GameplayLevel::unload() {
    topScreenMap.unloadData();
    bottomScreenMap.unloadData();
    player.unload();
}

void GameplayLevel::handleInput(InputHandler &input) {
    player.handleInput(input);
    jamManager.handleInput(input);
}

void GameplayLevel::update(int frame) {
    player.update();
    jamManager.update();
    camera.updateRenderBounds();
}

void GameplayLevel::renderTopScreen() {
    topScreenMap.render();
}

void GameplayLevel::renderBottomScreen() {
    bottomScreenMap.render(camera);
    jamManager.render(camera);
    player.render(camera);
    bottomScreenMap.renderDarkness(camera);
}