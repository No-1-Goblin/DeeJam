#pragma once
#include "BoundingBox.h"


class Camera
{
    public:
        Camera() {renderBounds.width = 256; renderBounds.height = 192;};
        ~Camera() {};
        void setFollowBox(BoundingBox* boxToFollow) {followBox = boxToFollow;};
        void updateRenderBounds() {renderBounds.setCentre(followBox->getCentre());};
        BoundingBox getRenderBounds() {return renderBounds;};
    protected:
        BoundingBox* followBox;
        Vector2i position248;
        BoundingBox renderBounds;
};