#pragma once
#include "Vector2i.h"

struct BoundingBox {
    public:
        int top;
        int left;
        int width;
        int height;
        void setCentre(Vector2i centrePosition) {left = centrePosition.x - width / 2; top = centrePosition.y - height / 2;};
        Vector2i getCentre() {return Vector2i(left + width / 2, top + height / 2);};
        bool checkCollision(BoundingBox otherBox) {return left < otherBox.left + otherBox.width && left + width > otherBox.left && top < otherBox.top + otherBox.height && top + height > otherBox.top;};
};