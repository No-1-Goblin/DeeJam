#include "WinLevel.h"

WinLevel::WinLevel(LevelHandler* levelHandler, GameState* state) : Level(levelHandler) {
    gameState = state;
}

WinLevel::~WinLevel() {

}

void WinLevel::load() {
    topScreenMap.loadData("in_game_top_screen", (u16*)night_skyPal, (u8*)night_skyBitmap);
    bottomScreenMap.loadData("in_game_top_screen", (u16*)newspaperPal, (u8*)newspaperBitmap);
}

void WinLevel::unload() {
    topScreenMap.unloadData();
    bottomScreenMap.unloadData();
}

void WinLevel::update(int frame) {
    fadeLevel--;
    if (fadeLevel < 0)
        fadeLevel = 0;
}

void WinLevel::renderTopScreen() {
    if (fadeLevel < 29) {
        topScreenMap.render();
    }
    glPolyFmt(POLY_ALPHA(fadeLevel) | POLY_CULL_NONE | POLY_ID(10));
    glBoxFilled(0, 0, 255, 191, RGB15(0, 0, 0));
}

void WinLevel::renderBottomScreen() {
    if (fadeLevel < 29) {
        bottomScreenMap.render();
    }
    glPolyFmt(POLY_ALPHA(fadeLevel) | POLY_CULL_NONE | POLY_ID(10));
    glBoxFilled(0, 0, 255, 191, RGB15(0, 0, 0));
}