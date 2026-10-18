#pragma once

#include "Tilemap.h"

class RevealableTilemap : public Tilemap {
    public:
        bool loadData(std::string filePath, u16* palette, u8* texture);
        void unloadData();
        void renderDarkness();
        void renderDarkness(Camera &camera);
        void revealTile(int tileX, int tileY);
        void revealTile(Vector2i tilePos);
        void revealTileAtWorldPosition(int worldPosX, int worldPosY);
        void revealTileAtWorldPosition(Vector2i worldPos);
        void setDarknessLevel(int darkLevel) {darknessLevel = darkLevel;};
        int getDarknesslevel() {return darknessLevel;};
    protected:
        std::vector<std::vector<bool>> revealedTiles;
        int darknessLevel = 29;
        int revealedLevel = 20;
};