#include "Level.h"

Level::Level(LevelHandler* lvlHandler) {
    levelHandler = lvlHandler;
}

Level::~Level() {

}

// Handle loading of assets here rather than in the constructor
// This is done to limit RAM/VRAM usage since levels will be constructed before the old level is unloaded
void Level::load() {
    
}

// Handle unloading of assets here
void Level::unload() {
    
}

// Handle input here
void Level::handleInput(InputHandler &input) {
    
}

// Update level elements here
void Level::update(int frame) {

}

// Rendering code for the top screen
// glBegin2D and glEnd2D should not be in here, as they are called in the main loop
void Level::renderTopScreen() {

}

// Rendering code for the top screen
// glBegin2D and glEnd2D should not be in here, as they are called in the main loop
void Level::renderBottomScreen() {

}