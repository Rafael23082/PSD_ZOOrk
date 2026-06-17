//
// Created by Richard Skarbez on 5/7/23.
//

#include "Character.h"
#include <iostream>
#include "StatusEffect.h"

Character::Character(const std::string &n, const std::string &d) : GameObject(n, d) {}

void Character::addItem(std::shared_ptr<Item> item){
    inventory.push_back(item);
}

std::shared_ptr<Item> Character::removeItem(const std::string& itemName) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if ((*it)->getName() == itemName) {
            std::shared_ptr<Item> item = *it;
            inventory.erase(it);
            return item;
        }
    }
    return nullptr;
}

std::shared_ptr<Item> Character::findItem(const std::string& itemName) {
    for (const auto& item : inventory) {
        if (item->getName() == itemName) {
            return item;
        }
    }
    return nullptr;
}

bool Character::hasStatusEffect(StatusEffect::EffectType type) {
    return activeEffects.find(type) != activeEffects.end();
}

void Character::addStatusEffect(StatusEffect::EffectType type) {
    activeEffects.insert(type);
}

void Character::removeStatusEffect(StatusEffect::EffectType type) {
    activeEffects.erase(type);
}