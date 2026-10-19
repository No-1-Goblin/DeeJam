#pragma once

enum class LevelState {
    STANDARD,
    TUTORIALTHROWJAM,
    TUTORIALCOLLECTJUTE,
    TUTORIALOPENSHOP,
    TUTORIALUSEMEDKIT,
    SHOP
};

class GameState {
    public:
        LevelState levelState = LevelState::TUTORIALTHROWJAM;
        int juteCount = 0;
        int damageUpgrades = 0;
        int armourUpgrades = 0;
        int medkits = 0;
        bool won = false;
};