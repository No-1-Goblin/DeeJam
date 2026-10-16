#include "GameplayLevel.h"

GameplayLevel::GameplayLevel(LevelHandler* levelHandler) : Level(levelHandler) {

}

GameplayLevel::~GameplayLevel() {

}

void GameplayLevel::load() {
    topScreenMap.loadData("in_game_top_screen", (u16*)icePal, (u8*)iceBitmap);
    bottomScreenMap.loadData("in_game_top_screen", (u16*)icePal, (u8*)iceBitmap);
    player.load(&bottomScreenMap);
    camera.setFollowBox(player.getCollisionBox());
}

void GameplayLevel::unload() {
    topScreenMap.unloadData();
    bottomScreenMap.unloadData();
    player.unload();
}

void GameplayLevel::handleInput(InputHandler &input) {
    player.handleInput(input);
}

void GameplayLevel::update(int frame) {
    player.update();
    camera.updateRenderBounds();
}

void GameplayLevel::renderTopScreen() {
    topScreenMap.render();
}

void GameplayLevel::renderBottomScreen() {
    bottomScreenMap.render(&camera);
    player.render(&camera);
}