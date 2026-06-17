#pragma once

class GameState {
    public:
        bool powerRestored = false;
        bool safePasswordKnown = false;
        bool magnesiumReady = false;
        bool solventReady = false;
        bool meatReady = false;
        bool trapCrafted = false;

        bool grueBaited = false;

        std::string equippedItem = "none";
};