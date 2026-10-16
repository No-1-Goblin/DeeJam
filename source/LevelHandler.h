#pragma once

class Level;

class LevelHandler {
    public:
        Level* getCurrentLevel() {return currentLevel;};
        void setCurrentLevel(Level* newLevel) {currentLevel = newLevel;};
        void loadLevel(Level* newLevel) {levelToLoad = newLevel; swapLevel = true;};
        void handleLevelSwaps();
    protected:
        Level* currentLevel;        // Currently loaded level
        Level* levelToLoad;         // Level to load, assigned by loadLevel
        bool swapLevel = false;     // Whether there is a level to swap to at the end of the main loop
};