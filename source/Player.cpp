#include "Player.h"

Player::Player() {
    
}

Player::~Player() {

}

void Player::load(Tilemap* tilemap) {
    levelMap = tilemap;
    textureID = glLoadTileSet(&playerTexture, 16, 16, 16, 16, GL_RGB256, TEXTURE_SIZE_16, TEXTURE_SIZE_16, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, player_spritePalLen, (u16*)player_spritePal, (u8*)player_spriteBitmap);
    texture = &playerTexture;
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
}

void Player::update() {
    position248 = position248 + moveVector * speed248;
    Vector2i positionRaw = getPositionRaw();
    collisionBox.left = positionRaw.x;
    collisionBox.top = positionRaw.y;
}