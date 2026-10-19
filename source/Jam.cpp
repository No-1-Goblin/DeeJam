#include "Jam.h"

Jam::Jam() {

}

Jam::~Jam() {

}

void Jam::load(glImage* jamTexture, GameState* gameState) {
    texture = jamTexture;
    damage = 30 + gameState->damageUpgrades * 5;
    collisionBox.width = 8;
    collisionBox.height = 8;
    angle = rand() % INT32_MAX;
}

void Jam::setDirection(Vector2i direction) {
    int64_t sqMagnitude = (int64_t)direction.x * (int64_t)direction.x + (int64_t)direction.y * (int64_t)direction.y;
    // This should never happen but whatever
    if (sqMagnitude == 0) {
        velocity = Vector2i(0, 0);
    }
    int64_t magnitude = std::sqrt(sqMagnitude);
    velocity = Vector2i((direction.x * 256) / magnitude, (direction.y * 256) / magnitude) * speed248;
    velocity.x = velocity.x / 256;
    velocity.y = velocity.y / 256;
}

bool Jam::update(Tilemap* levelMap, ZombieManager* zombieManager) {
    lifetime--;
    if (lifetime == 0)
        return true;
    angle += rotateSpeed;
    position248 = position248 + velocity;
    Vector2i positionRaw = getPositionRaw();
    collisionBox.left = positionRaw.x;
    collisionBox.top = positionRaw.y;
    if (levelMap->checkCollisionAtWorldSpace(positionRaw) || levelMap->checkCollisionAtWorldSpace(positionRaw.x + collisionBox.width - 1, positionRaw.y) || levelMap->checkCollisionAtWorldSpace(positionRaw.x, positionRaw.y + collisionBox.height - 1) || levelMap->checkCollisionAtWorldSpace(positionRaw.x + collisionBox.width - 1, positionRaw.y + collisionBox.height - 1)) {
        return true;
    }
    std::vector<Zombie>* spawnedZombies = zombieManager->getSpawnedZombies();
    for (int i = 0; i < spawnedZombies->size(); i++) {
        if (collisionBox.checkCollision(*spawnedZombies->at(i).getCollisionBox())) {
            spawnedZombies->at(i).damage(damage);
            return true;
        }
    }
    return false;
}

void Jam::render(Camera &camera) {
    if (texture != nullptr) {
        Vector2i renderPos = getPositionRaw() + Vector2i(collisionBox.width / 2, collisionBox.height / 2);
        renderPos.x -= camera.getRenderBounds().left;
        renderPos.y -= camera.getRenderBounds().top;
        glSpriteRotate(renderPos.x, renderPos.y, angle, flipped, texture);
    }
}