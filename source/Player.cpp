#include "Player.h"

Player::Player() {

}

Player::~Player() {

}

void Player::load(Tilemap* tilemap) {
    levelMap = tilemap;
    textureID = glLoadTileSet(&playerTexture, 16, 16, 16, 16, GL_RGB256, TEXTURE_SIZE_16, TEXTURE_SIZE_16, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, penguinPalLen, (u16*)penguinPal, (u8*)penguinBitmap);
    texture = &playerTexture;
}

void Player::unload() {
    if (textureID != -1) {
        glDeleteTextures(1, &textureID);
    }
    textureID = -1;
}

void Player::handleInput(InputHandler& inputHandler) {
    
}

void Player::update() {
    
}