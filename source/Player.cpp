#include "Player.h"

Player::Player() {
    
}

Player::~Player() {

}

void Player::load(Tilemap* tilemap, JuteManager* jManager, GameState* state) {
    levelMap = tilemap;
    juteManager = jManager;
    gameState = state;
    playerTexture.resize(4);
    textureID = glLoadTileSet(playerTexture.data(), 16, 16, 32, 32, GL_RGB256, TEXTURE_SIZE_32, TEXTURE_SIZE_32, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, player_spritePalLen, (u16*)player_spritePal, (u8*)player_spriteBitmap);
    texture = &playerTexture[0];
    collisionBox.width = 16;
    collisionBox.height = 16;
}

void Player::unload() {
    if (textureID != -1) {
        glDeleteTextures(1, &textureID);
    }
    textureID = -1;
}

void Player::handleInput(InputHandler& inputHandler) {
    moveVector.x = ((inputHandler.getKeysThisFrame() & KEY_LEFT) ? -1 : 0) + ((inputHandler.getKeysThisFrame() & KEY_RIGHT) ? 1 : 0);
    moveVector.y = ((inputHandler.getKeysThisFrame() & KEY_UP) ? -1 : 0) + ((inputHandler.getKeysThisFrame() & KEY_DOWN) ? 1 : 0);
    if (moveVector.x == 0 && moveVector.y == -1) {
        texture = &playerTexture[0];
        flipped = GL_FLIP_NONE;
    } else if (moveVector.x == 0 && moveVector.y == 1) {
        texture = &playerTexture[0];
        flipped = GL_FLIP_V;
    } else if (moveVector.x == 1 && moveVector.y == -1) {
        texture = &playerTexture[1];
        flipped = GL_FLIP_NONE;
    } else if (moveVector.x == 1 && moveVector.y == 1) {
        texture = &playerTexture[3];
        flipped = GL_FLIP_NONE;
    } else if (moveVector.x == -1 && moveVector.y == 0) {
        texture = &playerTexture[2];
        flipped = GL_FLIP_H;
    } else if (moveVector.x == 1 && moveVector.y == 0) {
        texture = &playerTexture[2];
        flipped = GL_FLIP_NONE;
    } else if (moveVector.x == -1 && moveVector.y == -1) {
        texture = &playerTexture[1];
        flipped = GL_FLIP_H;
    } else if (moveVector.x == -1 && moveVector.y == 1) {
        texture = &playerTexture[3];
        flipped = GL_FLIP_H;
    }
    if (inputHandler.getKeysPressed() & KEY_A && gameState->medkits > 0 && health < 100) {
        gameState->medkits--;
        health += 50;
        if (health > 100) {
            health = 100;
        }
    }
}

bool Player::update() {
    handleMovement();
    revealTiles();
    checkForJute();
    if (immunityFrames > 0)
        immunityFrames--;
    return (health > 0);
}

void Player::handleMovement() {
    Vector2i oldPos = position248;
    position248.x = position248.x + moveVector.x * ((moveVector.y  == 0) ? speed248 : ((speed248 * 181) >> 8));
    if (levelMap->checkCollisionAtWorldSpace(getPositionRaw()) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x + collisionBox.width - 1, getPositionRaw().y) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x, getPositionRaw().y + collisionBox.height - 1) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x + collisionBox.width - 1, getPositionRaw().y + collisionBox.height - 1)) {
        int tileSizeX = levelMap->tileSizeX << 8;
        if (moveVector.x == -1) {
            position248.x = ((position248.x + tileSizeX - 1) / tileSizeX) * tileSizeX;
        }
        else if (moveVector.x == 1) {
            position248.x = (position248.x / tileSizeX) * tileSizeX;
        }
    }
    position248.y = position248.y + moveVector.y * ((oldPos.x == position248.x) ? speed248 : ((speed248 * 181) >> 8));
    if (levelMap->checkCollisionAtWorldSpace(getPositionRaw()) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x + collisionBox.width - 1, getPositionRaw().y) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x, getPositionRaw().y + collisionBox.height - 1) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x + collisionBox.width - 1, getPositionRaw().y + collisionBox.height - 1)) {
        int tileSizeY = levelMap->tileSizeY << 8;
        if (moveVector.y == -1) {
            position248.y = ((position248.y + tileSizeY - 1) / tileSizeY) * tileSizeY;
        }
        else if (moveVector.y == 1) {
            position248.y = (position248.y / tileSizeY) * tileSizeY;
        }
    }
    if (oldPos.y == position248.y) {
        position248.x = oldPos.x;
        position248.x = position248.x + moveVector.x * speed248;
        if (levelMap->checkCollisionAtWorldSpace(getPositionRaw()) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x + collisionBox.width - 1, getPositionRaw().y) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x, getPositionRaw().y + collisionBox.height - 1) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x + collisionBox.width - 1, getPositionRaw().y + collisionBox.height - 1)) {
            int tileSizeX = levelMap->tileSizeX << 8;
            if (moveVector.x == -1) {
                position248.x = ((position248.x + tileSizeX - 1) / tileSizeX) * tileSizeX;
            }
            else if (moveVector.x == 1) {
                position248.x = (position248.x / tileSizeX) * tileSizeX;
            }
        }
    }
    Vector2i positionRaw = getPositionRaw();
    collisionBox.left = positionRaw.x;
    collisionBox.top = positionRaw.y;
}

void Player::revealTiles() {
    RevealableTilemap* revealableMap = static_cast<RevealableTilemap*>(levelMap);
    Vector2i tilePos = revealableMap->worldSpaceToTilePos(collisionBox.getCentre());
    for (int x = tilePos.x - 1; x <= tilePos.x + 1; x++) {
        revealableMap->revealTile(x, tilePos.y - 2);
        revealableMap->revealTile(x, tilePos.y + 2);
    }
    for (int x = tilePos.x - 2; x <= tilePos.x + 2; x++) {
        for (int y = tilePos.y - 1; y <= tilePos.y + 1; y++) {
            revealableMap->revealTile(x, y);
        }
    }
}

void Player::checkForJute() {
    std::vector<Jute>* spawnedJute = juteManager->getSpawnedJute();
    for (int i = 0; i < spawnedJute->size(); i++) {
        if (collisionBox.checkCollision(*spawnedJute->at(i).getCollisionBox())) {
            gameState->juteCount += spawnedJute->at(i).getQuantity();
            spawnedJute->erase(spawnedJute->begin() + i);
            i--;
        }
    }
}