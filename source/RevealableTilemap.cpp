#include "RevealableTilemap.h"

bool RevealableTilemap::loadData(std::string filePath, u16* palette, u8* texture) {
    if (Tilemap::loadData(filePath, palette, texture)) {
        // Resize revealed tiles vector
        revealedTiles.clear();
        revealedTiles.resize(mapSizeY);
        for (int y = 0; y < mapSizeY; y++)
        {
            // Gotta resize each subvector
            revealedTiles[y].resize(mapSizeX);
            for (int x = 0; x < mapSizeX; x++)
            {
                // Hide all tiles to start with
                revealedTiles[y][x] = false;
            }
        }
        return true;
    }
    return false;
}

void RevealableTilemap::unloadData() {
    Tilemap::unloadData();
    revealedTiles.clear();
}

void RevealableTilemap::renderDarkness() {
    for (int y = 0; y < mapSizeY; y++) {
        for (int x = 0; x < mapSizeX; x++) {
            // True is revealed, so we only render darkness on false
            if (!revealedTiles[y][x]) {
                glPolyFmt(POLY_ALPHA(darknessLevel) | POLY_CULL_NONE | POLY_ID(3));
                glBoxFilled(x * tileSizeX, y * tileSizeY, (x + 1) * tileSizeX, (y + 1) * tileSizeX, RGB15(0, 0, 0));
            }
        }
    }
}

void RevealableTilemap::renderDarkness(Camera &camera) {
    Vector2i renderOffset(camera.getRenderBounds().left % tileSizeX, camera.getRenderBounds().top % tileSizeY);
    Vector2i renderCount(256 / tileSizeX + 1, 192 / tileSizeY + 1);
    Vector2i renderBegin(camera.getRenderBounds().left / tileSizeX, camera.getRenderBounds().top / tileSizeY);
    for (int y = 0; y < renderCount.y; y++) {
        for (int x = 0; x < renderCount.x; x++) {
            // Make sure we're within bounds
            if (x + renderBegin.x >= 0 && x + renderBegin.x < mapSizeX && y + renderBegin.y >= 0 && y + renderBegin.y < mapSizeY) {
                // True is revealed, so we only render darkness on false
                if (!revealedTiles[y + renderBegin.y][x + renderBegin.x]) {
                    glPolyFmt(POLY_ALPHA(darknessLevel) | POLY_CULL_NONE | POLY_ID(3));
                    glBoxFilled(x * tileSizeX - renderOffset.x, y * tileSizeY - renderOffset.y, (x + 1) * tileSizeX - renderOffset.x, (y + 1) * tileSizeY - renderOffset.y, RGB15(0, 0, 0));
                }
                else {
                    glPolyFmt(POLY_ALPHA(revealedLevel) | POLY_CULL_NONE | POLY_ID(3));
                    glBoxFilled(x * tileSizeX - renderOffset.x, y * tileSizeY - renderOffset.y, (x + 1) * tileSizeX - renderOffset.x, (y + 1) * tileSizeY - renderOffset.y, RGB15(0, 0, 0));
                }
            }
            else {
                glPolyFmt(POLY_ALPHA(revealedLevel) | POLY_CULL_NONE | POLY_ID(3));
                glBoxFilled(x * tileSizeX - renderOffset.x, y * tileSizeY - renderOffset.y, (x + 1) * tileSizeX - renderOffset.x, (y + 1) * tileSizeY - renderOffset.y, RGB15(0, 0, 0));
            }
        }
    }
}

void RevealableTilemap::revealTile(int tileX, int tileY) {
    if (tileX >= 0 && tileX < mapSizeX && tileY >= 0 && tileY < mapSizeY)
        revealedTiles[tileY][tileX] = true;
}

void RevealableTilemap::revealTile(Vector2i tilePos) {
    revealTile(tilePos.x, tilePos.y);
}

void RevealableTilemap::revealTileAtWorldPosition(int worldPosX, int worldPosY) {
    Vector2i tilePos = worldSpaceToTilePos(worldPosX, worldPosY);
    revealTile(tilePos.x, tilePos.y);
}

void RevealableTilemap::revealTileAtWorldPosition(Vector2i worldPos) {
    revealTileAtWorldPosition(worldPos.x, worldPos.y);
}