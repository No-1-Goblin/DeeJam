#pragma once

#include <nds.h>
#include <gl2d.h>
#include <vector>
#include "TextureHelpers.h"

class Font {
    public:
        void load(int charSetCount, int charSetWidth, int charSetHeight, int charWidth, int charHeight, int fontPalLength, u16* fontPal, u8* fontBitmap);
        void unload();
        std::vector<glImage> getTextures() {return fontTextures;};
        int getCharSizeX() {return charSizeX;};
        int getCharSizeY() {return charSizeY;};
    protected:
        std::vector<glImage> fontTextures;
        int textureID = -1;
        int charSizeX, charSizeY;
};