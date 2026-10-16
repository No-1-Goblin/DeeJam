#include "Font.h"

void Font::load(int charSetCount, int charSetWidth, int charSetHeight, int charWidth, int charHeight, int fontPalLength, u16* fontPal, u8* fontBitmap) {
    fontTextures.resize(charSetCount);
    charSizeX = charWidth;
    charSizeY = charHeight;
    textureID = glLoadTileSet(&fontTextures[0], charWidth, charHeight, charWidth * charSetWidth, charHeight * charSetHeight, GL_RGB256, sizeToEnum(charWidth * charSetWidth), sizeToEnum(charHeight * charSetHeight), GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF|GL_TEXTURE_COLOR0_TRANSPARENT, fontPalLength, fontPal, fontBitmap);
}

void Font::unload() {
    if (textureID != -1) {
        glDeleteTextures(1, &textureID);
    }
    textureID = -1;
}