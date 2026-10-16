#pragma once
#include <nds.h>
#include "Vector2i.h"

class InputHandler {
    public:
        void updateKeys();
        int getKeysThisFrame();
        int getKeysLastFrame();
        int getKeysPressed();
        Vector2i getTouchPosition();
        bool touchPressed();
        bool touchThisFrame();
        bool touchLastFrame();
    protected:
        int keysThisFrame = 0;
        int keysLastFrame = 0;
        Vector2i touchPos;
        Vector2i touchPosLastFrame;
};