#include "InputHandler.h"

void InputHandler::updateKeys() {
    scanKeys();
    keysLastFrame = keysThisFrame;
    keysThisFrame = keysCurrent();
    touchPosition touch;
    touchRead(&touch);
    touchPosLastFrame = touchPos;
    touchPos = Vector2i(touch.px, touch.py);
}

int InputHandler::getKeysLastFrame() {
    return keysLastFrame;
}

int InputHandler::getKeysThisFrame() {
    return keysThisFrame;
}

int InputHandler::getKeysPressed() {
    return keysThisFrame & ~keysLastFrame;
}

Vector2i InputHandler::getTouchPosition() {
    return touchPos;
}

bool InputHandler::touchPressed() {
    return touchThisFrame() && !touchLastFrame();
}

bool InputHandler::touchThisFrame() {
    return (keysThisFrame & KEY_TOUCH);
}

bool InputHandler::touchLastFrame() {
    return (keysLastFrame & KEY_TOUCH);
}