#pragma once
#include <string>

class StatusEffect {
    public:
        enum class EffectType { NONE, FLYING, ILLUMINATING };

        StatusEffect(EffectType type, std::string name, std::string description, int duration);

        void tick();
        bool isExpired();

        EffectType getType();
        std::string getName();
        std::string getDescription();

    private:
        EffectType type;
        std::string name;
        std::string description;
        int remainingTurns;
    };