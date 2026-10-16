#include "Sprite.h"

Sprite::Sprite() {
    
}

Sprite::~Sprite() {

}

void Sprite::setTexture(glImage* newTexture) {
    texture = newTexture;
}

void Sprite::render() {
    if (texture != nullptr) {
        Vector2i renderPos = getPositionRaw();
        glSprite(renderPos.x, renderPos.y, flipped, texture);
    }
}

void Sprite::render(Camera* camera) {
    if (texture != nullptr) {
        Vector2i renderPos = getPositionRaw();
        renderPos.x -= camera->getRenderBounds().left;
        renderPos.y -= camera->getRenderBounds().top;
        glSprite(renderPos.x, renderPos.y, flipped, texture);
    }
}

void Sprite::setPositionRaw(Vector2i rawPosition) {
    position248 = Vector2i(rawPosition.x << 8, rawPosition.y << 8);
}

void Sprite::setPosition248(Vector2i pos248) {
    position248 = pos248;
}

Vector2i Sprite::getPositionRaw() {
    return Vector2i(position248.x >> 8, position248.y >> 8);
}

Vector2i Sprite::getPosition248() {
    return position248;
}

GL_FLIP_MODE Sprite::getFlipped() {
    return flipped;
}