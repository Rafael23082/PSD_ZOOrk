#include "StatusEffect.h"

StatusEffect::StatusEffect(EffectType type, std::string name, std::string description, int duration): type(type), name(name), description(description), remainingTurns(duration) {}

void StatusEffect::tick() {
    if (remainingTurns > 0) {
        remainingTurns--;
    }
}

bool StatusEffect::isExpired() {
    return remainingTurns == 0;
}

StatusEffect::EffectType StatusEffect::getType() {
    return type;
}

std::string StatusEffect::getName() {
    return name;
}

std::string StatusEffect::getDescription() {
    return description;
}