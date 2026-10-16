#pragma once

#include <string>
#include "Font.h"
#include "Vector2i.h"

class TextDisplay {
    public:
        void render();
        void setFont(Font* fontPtr) {font = fontPtr;};
        void setText(std::string newText) {text = newText; centredX = SCREEN_WIDTH / 2 - font->getCharSizeX() / 2 * text.size();};
        void setCentred(bool centreText) {centred = centreText;};
        void setPosition(int xPos, int yPos) {setPosition(Vector2i(xPos, yPos));};
        void setPosition(Vector2i newPos) {position = newPos;};
    protected:
        Font* font;
        std::string text;
        Vector2i position;
        bool centred = false;
        int centredX = 0;
};