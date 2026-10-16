#include "TextDisplay.h"


void TextDisplay::render() {
    for (int i = 0; text.begin() + i != text.end(); i++) {
        int character = text[i] - 32;
        glSprite((centred ? centredX : position.x) + i * font->getCharSizeX(), position.y, GL_FLIP_NONE, &font->getTextures()[character]);
    }
}