//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_CHARACTER_H
#define ZOORK_CHARACTER_H

#include "GameObject.h"
#include "Item.h"
#include <vector>
#include "Item.h"
#include <unordered_set>
#include "StatusEffect.h"

class Item;

class Character : public GameObject {
public:
    Character(const std::string &, const std::string &);

    void addItem(std::shared_ptr<Item>);
    std::shared_ptr<Item> removeItem(const std::string &);
    std::shared_ptr<Item> findItem(const std::string&);

    bool hasStatusEffect(StatusEffect::EffectType type);
    void addStatusEffect(StatusEffect::EffectType type);
    void removeStatusEffect(StatusEffect::EffectType type);

protected:
    std::vector<std::shared_ptr<Item>> inventory;

    std::unordered_set<StatusEffect::EffectType> activeEffects;

    //    int health;
//    int attack;
//    int move;
//    int initiative;
};

#endif //ZOORK_CHARACTER_H
