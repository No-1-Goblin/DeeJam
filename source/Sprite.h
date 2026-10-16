#pragma once

#include <nds.h>
#include <gl2d.h>
#include "Vector2i.h"
#include "Camera.h"

class Sprite {
    public:
        Sprite();
        ~Sprite();
        void setTexture(glImage* newTexture);
        void render();
        void render(Camera* camera);
        void setPositionRaw(Vector2i rawPosition);
        void setPosition248(Vector2i pos248);
        void setFlipped(GL_FLIP_MODE flipMode);
        Vector2i getPositionRaw();
        Vector2i getPosition248();
        GL_FLIP_MODE getFlipped();
    protected:
        glImage* texture = nullptr;
        Vector2i position248;
        GL_FLIP_MODE flipped = GL_FLIP_NONE;
};