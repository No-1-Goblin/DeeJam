#include "Zombie.h"

Zombie::Zombie() {

}

Zombie::~Zombie() {

}

void Zombie::load(glImage* zombieTexture) {
    texture = zombieTexture;
    collisionBox.width = 16;
    collisionBox.height = 16;
}

bool Zombie::update(Tilemap* levelMap, Player* player) {
    if (health <= 0)
        return true;
    Vector2i moveVector = player->getCollisionBox()->getCentre() - collisionBox.getCentre();
    int speed = speed248;
    int sqrMagnitude = moveVector.x * moveVector.x + moveVector.y * moveVector.y;
    if (sqrMagnitude < aggroRange * aggroRange)
        aggressive = true;
    if (aggressive || bounceTimer > 0) {
        angle = (static_cast<int>(std::atan2(moveVector.y, moveVector.x) * 256) * 32768 / (static_cast<int>(6.28318530718 * 256))) & 32767;
        if (bounceTimer > 0) {
            bounceTimer--;
            moveVector = bounceVector;
            speed = bounceSpeed248;
        }
        Vector2i oldPos = position248;
        if (moveVector.x != 0) {
            moveVector.x = (moveVector.x > 0) ? 1 : -1;
        }
        if (moveVector.y != 0) {
            moveVector.y = (moveVector.y > 0) ? 1 : -1;
        }
        position248.x = position248.x + moveVector.x * ((moveVector.y  == 0) ? speed : ((speed * 181) >> 8));
        if (levelMap->checkCollisionAtWorldSpace(getPositionRaw()) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x + collisionBox.width - 1, getPositionRaw().y) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x, getPositionRaw().y + collisionBox.height - 1) || levelMap->checkCollisionAtWorldSpace(getPositionRaw().x + collisionBox.width - 1, getPositionRaw().y + collisionBox.height - 1)) {
            int tileSizeX = levelMap->tileSizeX << 8;
            if (moveVector.x == -1) {
                position248.x = ((position248.x + tileSizeX - 1) / tileSizeX) * tileSizeX;
            }
            else if (moveVector.x == 1) {
                position248.x = (position248.x / tileSizeX) * tileSizeX;
            }
        }
        position248.y = position248.y + moveVector.y * ((oldPos.x == position248.x) ? speed : ((speed * 181) >> 8));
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
            position248.x = position248.x + moveVector.x * speed;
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
    }
    if (sqrMagnitude > deaggroRange * deaggroRange)
        aggressive = false;
    Vector2i positionRaw = getPositionRaw();
    collisionBox.left = positionRaw.x;
    collisionBox.top = positionRaw.y;
    if (collisionBox.checkCollision(*player->getCollisionBox())) {
        bounceTimer = 30;
        bounceVector = collisionBox.getCentre() - player->getCollisionBox()->getCentre();
        player->damage(strength + rand() % 11 - 5);
    }
    return false;
}

void Zombie::render(Camera &camera) {
    if (texture != nullptr) {
        Vector2i renderPos = getPositionRaw() + Vector2i(collisionBox.width / 2, collisionBox.height / 2);
        renderPos.x -= camera.getRenderBounds().left;
        renderPos.y -= camera.getRenderBounds().top;
        glSpriteRotate(renderPos.x, renderPos.y, angle, flipped, texture);
    }
}