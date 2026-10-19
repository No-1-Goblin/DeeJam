#include "Jute.h"

Jute::Jute() {

}

Jute::~Jute() {

}

void Jute::load(glImage* juteTexture) {
    texture = juteTexture;
    quantity = rand() % 5 + 1;
    collisionBox.width = 8;
    collisionBox.height = 8;
    collisionBox.left = getPositionRaw().x;
    collisionBox.top = getPositionRaw().y;
}