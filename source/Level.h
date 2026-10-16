#pragma once
#include <nds.h>
#include "InputHandler.h"
#include "Vector2i.h"
#include "LevelHandler.h"

class Level {
    public:
        Level(LevelHandler* levelHandler);
        ~Level();
        virtual void load();
        virtual void handleInput(InputHandler &input);
        virtual void update(int frame);
        virtual void renderTopScreen();
        virtual void renderBottomScreen();
        virtual void unload();
    protected:
        LevelHandler* levelHandler;     // Reference to level handler to allow for level switch calls from within level
};