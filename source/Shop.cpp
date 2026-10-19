#include "Shop.h"

void Shop::load(GameState* state, Font* font) {
    gameState = state;
    font16x = font;
    
    tutorial.setFont(font16x);
    tutorial.setPosition(Vector2i(0, 16));
    tutorial.setCentred(true);
    tutorial.setText("TAP BUY MEDKIT");
    armour.setFont(font16x);
    armour.setPosition(Vector2i(0, 48));
    damage.setFont(font16x);
    damage.setPosition(Vector2i(0, 80));
    medkit.setFont(font16x);
    medkit.setPosition(Vector2i(0, 112));
    newspaper.setFont(font16x);
    newspaper.setPosition(Vector2i(0, 144));
}

void Shop::unload() {

}

bool Shop::handleInput(InputHandler &inputHandler) {
    if (gameState->levelState == LevelState::STANDARD || gameState->levelState == LevelState::TUTORIALOPENSHOP) {
        if (inputHandler.getKeysPressed() & KEY_START) {
            if (gameState->levelState == LevelState::TUTORIALOPENSHOP) {
                isTutorial = true;
            }
            gameState->levelState = LevelState::SHOP;
        }
    } else if (inputHandler.getKeysPressed() & KEY_START) {
        if (!isTutorial) {
            gameState->levelState = LevelState::STANDARD;
        } else if (boughtMedkit) {
            isTutorial = false;
            gameState->levelState = LevelState::TUTORIALUSEMEDKIT;
        }
    }
    if (gameState->levelState == LevelState::SHOP) {
        if (inputHandler.touchPressed()) {
            if (inputHandler.getTouchPosition().y >= 48 && inputHandler.getTouchPosition().y < 80) {
                if (gameState->juteCount >= armourCost * (gameState->armourUpgrades + 1)) {
                    gameState->juteCount -= armourCost * (gameState->armourUpgrades + 1);
                    gameState->armourUpgrades++;
                }
            } else if (inputHandler.getTouchPosition().y >= 80 && inputHandler.getTouchPosition().y < 112) {
                if (gameState->juteCount >= damageCost * (gameState->damageUpgrades + 1)) {
                    gameState->juteCount -= damageCost * (gameState->damageUpgrades + 1);
                    gameState->damageUpgrades++;
                }
            } else if (inputHandler.getTouchPosition().y >= 112 && inputHandler.getTouchPosition().y < 144) {
                if (!boughtMedkit) {
                    if (gameState->juteCount >= 1) {
                        gameState->juteCount -= 1;
                        boughtMedkit = true;
                        gameState->medkits++;
                        tutorial.setText("PRESS START");
                    }
                } else if (gameState->juteCount >= medkitCost) {
                    gameState->juteCount -=  medkitCost;
                    gameState->medkits++;
                }
            } else if (inputHandler.getTouchPosition().y >= 144 && inputHandler.getTouchPosition().y < 176) {
                if (gameState->juteCount >= newspaperCost) {
                    gameState->juteCount -= newspaperCost;
                    return true;
                }
            }
        }
    }
    return false;
}

void Shop::render() {
    if (isTutorial)
        tutorial.render();
    glPolyFmt(POLY_ALPHA(20) | POLY_CULL_NONE | POLY_ID(5));
    glBoxFilled(0, 40, 255, 192, RGB15(128, 128, 128));
    glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(0));
    armour.setText("ARMOUR:" + std::to_string(gameState->armourUpgrades * 3) + " BUY:" + std::to_string(armourCost * (gameState->armourUpgrades + 1)));
    armour.render();
    damage.setText("DAMAGE:" + std::to_string(gameState->damageUpgrades * 5) + " BUY:" + std::to_string(damageCost * (gameState->damageUpgrades + 1)));
    damage.render();
    medkit.setText("MEDKIT:" + std::to_string(gameState->medkits) + " BUY:" + std::to_string(boughtMedkit ? medkitCost : 1));
    medkit.render();
    newspaper.setText("NEWSPAPER: " + std::to_string(newspaperCost));
    newspaper.render();
}