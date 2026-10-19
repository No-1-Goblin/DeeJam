#include "IntroLevel.h"
#include "GameplayLevel.h"

IntroLevel::IntroLevel(LevelHandler* levelHandler, GameState* state) : Level(levelHandler) {
    gameState = state;
}

IntroLevel::~IntroLevel() {

}

void IntroLevel::load() {
    topScreenMap.loadData("in_game_top_screen", (u16*)night_skyPal, (u8*)night_skyBitmap);
    font16x.load(64, 8, 8, 16, 16, font16x16PalLen, (u16*)font16x16Pal, (u8*)font16x16Bitmap);
    whatATerrible.setFont(&font16x);
    whatATerrible.setPosition(Vector2i(0, 32));
    whatATerrible.setCentred(true);
    whatATerrible.setText("WHAT A TERRIBLE");

    nightmare.setFont(&font16x);
    nightmare.setPosition(Vector2i(0, 48));
    nightmare.setCentred(true);
    nightmare.setText("NIGHTMARE!");

    timeToGet.setFont(&font16x);
    timeToGet.setPosition(Vector2i(0, 128));
    timeToGet.setCentred(true);
    timeToGet.setText("TIME TO GET");

    myNewspaper.setFont(&font16x);
    myNewspaper.setPosition(Vector2i(0, 144));
    myNewspaper.setCentred(true);
    myNewspaper.setText("MY NEWSPAPER");
}

void IntroLevel::unload() {
    topScreenMap.unloadData();
}

void IntroLevel::update(int frame) {
    frameCounter++;
    fadeLevel += fadeDirection;
    if (fadeLevel < 0)
        fadeLevel = 0;
    if (fadeLevel > 31) {
        fadeLevel = 31;
        levelHandler->loadLevel(new GameplayLevel(levelHandler, gameState));
    }
    if (frameCounter > 180)
        fadeDirection = 1;
}

void IntroLevel::renderTopScreen() {
    if (fadeLevel < 29) {
        topScreenMap.render();
    }
    glPolyFmt(POLY_ALPHA(fadeLevel) | POLY_CULL_NONE | POLY_ID(10));
    glBoxFilled(0, 0, 255, 191, RGB15(0, 0, 0));
}

void IntroLevel::renderBottomScreen() {
    if (fadeLevel < 29) {
        whatATerrible.render();
        nightmare.render();
        timeToGet.render();
        myNewspaper.render();
    }
    glPolyFmt(POLY_ALPHA(fadeLevel) | POLY_CULL_NONE | POLY_ID(10));
    glBoxFilled(0, 0, 255, 191, RGB15(0, 0, 0));
}