#include "GameplayLevel.h"
#include "IntroLevel.h"
#include "WinLevel.h"

GameplayLevel::GameplayLevel(LevelHandler* levelHandler, GameState* state) : Level(levelHandler) {
    gameState = state;
}

GameplayLevel::~GameplayLevel() {

}

void GameplayLevel::load() {
    gameState->levelState = LevelState::TUTORIALTHROWJAM;
    topScreenMap.loadData("in_game_top_screen", (u16*)night_skyPal, (u8*)night_skyBitmap);
    bottomScreenMap.loadData("level", (u16*)forest_tilesPal, (u8*)forest_tilesBitmap);
    player.load(&bottomScreenMap, &juteManager, gameState);
    player.setPositionRaw(Vector2i(16 * 8, 16 * 54));
    jamManager.load(&player, &bottomScreenMap, &zombieManager, gameState);
    zombieManager.load(&player, &bottomScreenMap, &juteManager);
    zombieManager.setZombieCount(0);
    zombieManager.spawnZombie(Vector2i(16 * 12, 16 * 54));
    zombieManager.getSpawnedZombies()->at(0).makeStupid();
    juteManager.load();
    camera.setFollowBox(player.getCollisionBox());
    heartTextureID = glLoadTileSet(&heartTexture, 32, 32, 32, 32, GL_RGB256, TEXTURE_SIZE_32, TEXTURE_SIZE_32, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, heart_spritePalLen, (u16*)heart_spritePal, (u8*)heart_spriteBitmap);
    heartSprite.setTexture(&heartTexture);
    heartSprite.setPositionRaw(Vector2i(0, 0));
    juteTextureID = glLoadTileSet(&juteTexture, 32, 32, 32, 32, GL_RGB256, TEXTURE_SIZE_32, TEXTURE_SIZE_32, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, jute_spritePalLen, (u16*)jute_ui_spritePal, (u8*)jute_ui_spriteBitmap);
    juteSprite.setTexture(&juteTexture);
    juteSprite.setPositionRaw(Vector2i(0, 32));
    font16x.load(64, 8, 8, 16, 16, font16x16PalLen, (u16*)font16x16Pal, (u8*)font16x16Bitmap);
    healthDisplay.setFont(&font16x);
    healthDisplay.setPosition(Vector2i(32, 8));
    healthDisplay.setText("100");
    juteDisplay.setFont(&font16x);
    juteDisplay.setPosition(Vector2i(32, 40));
    juteDisplay.setText("0");
    tutorialText.setFont(&font16x);
    tutorialText.setPosition(Vector2i(16, 16));
    tutorialText.setText("TAP THE SCREEN");
    tutorialText.setCentred(true);
    tutorialText2.setFont(&font16x);
    tutorialText2.setPosition(Vector2i(16, 32));
    tutorialText2.setText("TO THROW JAM");
    tutorialText2.setCentred(true);
    for (int x = 8; x < 14; x++) {
        for (int y = 51; y < 57; y++) {
            bottomScreenMap.revealTile(x, y);
        }
    }
    shop.load(gameState, &font16x);
}

void GameplayLevel::unload() {
    topScreenMap.unloadData();
    bottomScreenMap.unloadData();
    jamManager.unload();
    zombieManager.unload();
    juteManager.unload();
    player.unload();
    if (heartTextureID != -1) {
        glDeleteTextures(1, &heartTextureID);
    }
    heartTextureID = -1;
    if (juteTextureID != -1) {
        glDeleteTextures(1, &juteTextureID);
    }
    juteTextureID = -1;
    font16x.unload();
    shop.unload();
}

void GameplayLevel::handleInput(InputHandler &input) {
    if (gameState->levelState != LevelState::SHOP) {
        player.handleInput(input);
        jamManager.handleInput(input);
    }
    if (shop.handleInput(input)) {
        gameState->won = true;
        fadeDirection = 1;
    }
}

void GameplayLevel::update(int frame) {
    if (fadeDirection != 1) {
        if (gameState->levelState != LevelState::SHOP) {
            if (!player.update())
                fadeDirection = 1;
            jamManager.update();
            zombieManager.update();
            camera.updateRenderBounds();
        }
        if (gameState->levelState == LevelState::TUTORIALTHROWJAM) {
            if (zombieManager.getSpawnedZombies()->size() == 0) {
                juteManager.spawnJute(Vector2i(16 * 12 + 4, 16 * 54 + 4));
                tutorialText.setText("COLLECT THE JUTE");
                tutorialText2.setText("");
                gameState->levelState = LevelState::TUTORIALCOLLECTJUTE;
            }
        } else if (gameState->levelState == LevelState::TUTORIALCOLLECTJUTE) {
            if (gameState->juteCount != 0) {
                tutorialText.setText("PRESS START TO");
                tutorialText2.setText("OPEN THE SHOP");
                gameState->levelState = LevelState::TUTORIALOPENSHOP;
            }
        } else if (gameState->levelState == LevelState::TUTORIALUSEMEDKIT) {
            if (player.getHealth() != 100) {
                tutorialText.setText("PRESS A TO");
                tutorialText2.setText("USE A MEDKIT");
            } else {
                tutorialText.setText("");
                tutorialText2.setText("");
                gameState->levelState = LevelState::STANDARD;
                for (int x = 14; x < 16; x++) {
                    for (int y = 51; y < 57; y++) {
                        bottomScreenMap.tiles[y][x] = 61;
                    }
                }
                zombieManager.setZombieCount(20);
            }
        }
    }
    healthDisplay.setText(std::to_string(player.getHealth()));
    juteDisplay.setText(std::to_string(gameState->juteCount));
    fadeLevel += fadeDirection;
    if (fadeLevel < 0)
        fadeLevel = 0;
    if (fadeLevel > 31) {
        fadeLevel = 31;
        if (gameState->won) {
            levelHandler->loadLevel(new WinLevel(levelHandler, gameState));
        } else if (player.getHealth() < 1) {
            levelHandler->loadLevel(new IntroLevel(levelHandler, gameState));
        }
    }
}

void GameplayLevel::renderTopScreen() {
    if (fadeLevel < 29) {
        topScreenMap.render();
        heartSprite.render();
        healthDisplay.render();
        juteSprite.render();
        juteDisplay.render();
    }
    glPolyFmt(POLY_ALPHA(fadeLevel) | POLY_CULL_NONE | POLY_ID(10));
    glBoxFilled(0, 0, 255, 191, RGB15(0, 0, 0));
}

void GameplayLevel::renderBottomScreen() {
    if (fadeLevel < 29) {
        bottomScreenMap.render(camera);
        if (gameState->levelState != LevelState::SHOP) {
            jamManager.render(camera);
            zombieManager.render(camera);
            juteManager.render(camera);
            player.render(camera);
        }
        bottomScreenMap.renderDarkness(camera);
        glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(0));
        if (gameState->levelState != LevelState::SHOP) {
            tutorialText.render();
            tutorialText2.render();
        } else {
            shop.render();
        }
    }
    glPolyFmt(POLY_ALPHA(fadeLevel) | POLY_CULL_NONE | POLY_ID(10));
    glBoxFilled(0, 0, 255, 191, RGB15(0, 0, 0));
}