#pragma once

#include <gl2d.h>
#include <vector>
#include <string>
#include "Vector2i.h"
#include "TextureHelpers.h"
#include "Camera.h"
#include <nds.h>

struct Tilemap {
    Tilemap() {};
    Tilemap(std::string filePath, u16* palette, u8* texture) {loadData(filePath, palette, texture);};
    ~Tilemap() {unloadData();};
    std::vector<glImage> textures;
    int textureImageID = -1;
    int32_t mapSizeX = 0;
    int32_t mapSizeY = 0;
    int32_t tileSizeX = 0;
    int32_t tileSizeY = 0;
    int32_t tilesetSizeX = 0;
    int32_t tilesetSizeY = 0;
    std::vector<bool> collisionFlags;
    std::vector<std::vector<int8_t>> tiles;

    bool loadData(std::string filePath, u16* palette, u8* texture);
    void unloadData();
    void render();
    void render(Camera &camera);
    Vector2i worldSpaceToTilePos(Vector2i worldSpacePos) { return worldSpaceToTilePos(worldSpacePos.x, worldSpacePos.y); };
    Vector2i worldSpaceToTilePos(int x, int y);
    Vector2i tilePosToWorldSpace(Vector2i tilePos) { return tilePosToWorldSpace(tilePos.x, tilePos.y); };
    Vector2i tilePosToWorldSpace(int x, int y);
    bool checkCollisionAtWorldSpace(Vector2i worldSpacePos) { return checkCollisionAtWorldSpace(worldSpacePos.x, worldSpacePos.y); };
    bool checkCollisionAtWorldSpace(int x, int y) { return checkCollisionAtTile(worldSpaceToTilePos(x, y)); };
    bool checkCollisionAtTile(Vector2i tilePos) { return checkCollisionAtTile(tilePos.x, tilePos.y); };
    bool checkCollisionAtTile(int x, int y);
};