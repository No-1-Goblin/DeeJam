#include "tilemap.h"

//-------------------------------------------------------
// load data from an ndstilemap file
// filepath excludes the file extension (i.e "tilemap.ndstilemap" would be "tilemap")
//-------------------------------------------------------
bool Tilemap::loadData(std::string filePath, u16* palette, u8* texture) {
    FILE* file = fopen(("nitro:/" + filePath + ".ndstilemap").c_str() ,"rb");
    if (file) {
        // Read file header
        fread(&mapSizeX, sizeof(int32_t), 1, file);
        fread(&mapSizeY, sizeof(int32_t), 1, file);
        fread(&tileSizeX, sizeof(int32_t), 1, file);
        fread(&tileSizeY, sizeof(int32_t), 1, file);
        fread(&tilesetSizeX, sizeof(int32_t), 1, file);
        fread(&tilesetSizeY, sizeof(int32_t), 1, file);

        // Resize collision flags vector
        collisionFlags.clear();
        collisionFlags.resize(tilesetSizeX * tilesetSizeY);
        for (unsigned int i = 0; i < collisionFlags.size(); i++)
        {
            // Read collision data
            // Currently just supports 1 (collision) or 0 (doesn't collide)
            uint8_t collisionByte = 0;
            fread(&collisionByte, sizeof(uint8_t), 1, file);
            collisionFlags[i] = (collisionByte != 0);
        }

        // Resize tiles vector
        tiles.clear();
        tiles.resize(mapSizeY);
        for (int y = 0; y < mapSizeY; y++)
        {
            // Gotta resize each subvector
            tiles[y].resize(mapSizeX);
            for (int x = 0; x < mapSizeX; x++)
            {
                // Read tile data
                int8_t tileIndex = -1;
                fread(&tileIndex, sizeof(int8_t), 1, file);
                tiles[y][x] = tileIndex;
            }
        }
        // Close file
        fclose(file);
        // Resize texture array
        textures.resize(tilesetSizeX * tilesetSizeY);
        // Calculate GL_TEXTURE_SIZE_ENUMs so we don't have to ask the user for these
        GL_TEXTURE_SIZE_ENUM sizeX = sizeToEnum(tilesetSizeX * tileSizeX);
        GL_TEXTURE_SIZE_ENUM sizeY = sizeToEnum(tilesetSizeY * tileSizeY);
        // Load texture and palette
        textureImageID = glLoadTileSet(&textures[0], tileSizeX, tileSizeY, tileSizeX * tilesetSizeX, tileSizeY * tilesetSizeY, GL_RGB256, sizeX, sizeY, GL_TEXTURE_WRAP_S|GL_TEXTURE_WRAP_T|TEXGEN_OFF, 256, palette, texture);
        return true;
    } else {
	    consoleDemoInit();
        std::string message = "Failed to load tilemap: " + filePath;
	    printf(message.c_str());
	    while (true)
	        swiWaitForVBlank();
    }


    return false;
}

void Tilemap::unloadData() {
    if (textureImageID != -1)
        glDeleteTextures(1, &textureImageID);
    textureImageID = -1;
    textures.clear();
    collisionFlags.clear();
    tiles.clear();
    mapSizeX = 0;
    mapSizeY = 0;
    tileSizeX = 0;
    tileSizeY = 0;
}

void Tilemap::render() {
    for (int y = 0; y < mapSizeY; y++) {
        for (int x = 0; x < mapSizeX; x++) {
            // -1 indicates no data, so don't render anything there
            if (tiles[y][x] >= 0) {
                glSprite(x * tileSizeX, y * tileSizeY, GL_FLIP_NONE, &textures.data()[tiles[y][x]]);
            }
        }
    }
}

void Tilemap::render(Camera* camera) {
    Vector2i renderOffset(camera->getRenderBounds().left % tileSizeX, camera->getRenderBounds().top % tileSizeY);
    Vector2i renderCount(256 / tileSizeX + 1, 192 / tileSizeY + 1);
    Vector2i renderBegin(camera->getRenderBounds().left / tileSizeX, camera->getRenderBounds().top / tileSizeY);
    for (int y = 0; y < renderCount.y; y++) {
        for (int x = 0; x < renderCount.x; x++) {
            // Make sure we're within bounds
            if (x + renderBegin.x >= 0 && x + renderBegin.x < mapSizeX && y + renderBegin.y >= 0 && y + renderBegin.y < mapSizeY) {
                // -1 indicates no data, so don't render anything there
                if (tiles[y + renderBegin.y][x + renderBegin.x] >= 0) {
                    glSprite(x * tileSizeX - renderOffset.x, y * tileSizeY - renderOffset.y, GL_FLIP_NONE, &textures.data()[tiles[y + renderBegin.y][x + renderBegin.x]]);
                }
            }
        }
    }
}

Vector2i Tilemap::worldSpaceToTilePos(int x, int y) {
    if (tileSizeX <= 0 || tileSizeY <= 0) {
        return Vector2i(-1, -1);
    }
    return Vector2i(x / tileSizeX, y / tileSizeY);
}

Vector2i Tilemap::tilePosToWorldSpace(int x, int y) {
    return Vector2i(x * tileSizeX, y * tileSizeY);
}

bool Tilemap::checkCollisionAtTile(int x, int y) {
    return collisionFlags[tiles[y][x]];
}