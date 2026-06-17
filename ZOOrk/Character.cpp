//
// Created by Richard Skarbez on 5/7/23.
//

#include "Character.h"
#include <iostream>

Character::Character(const std::string &n, const std::string &d) : GameObject(n, d) {}

void Character::addItem(Item* item){
    inventory.push_back(item);
}

Item* Character::removeItem(const std::string& itemName) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if ((*it)->getName() == itemName) {
            Item* item = *it;
            inventory.erase(it);
            return item;
        }
    }
    return nullptr;
}

Item* Character::findItem(const std::string& itemName) {
    for (const auto& item : inventory) {
        if (item->getName() == itemName) {
            return item;
        }
    }
    return nullptr;
}