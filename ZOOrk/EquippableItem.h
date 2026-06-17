#pragma once

#include "Item.h"
#include "StatusEffect.h"
#include <iostream>

class EquippableItem : public Item {
    public:
        EquippableItem(const std::string &n, const std::string &d, StatusEffect::EffectType effect, std::string eText, std::string uText);

        bool isEquipped();
        void setEquipped(bool status);

        virtual void equip(GameState& gameState, Player* player);
        virtual void unequip(GameState& gameState, Player* player);

    protected:
        StatusEffect::EffectType grantedEffect;
        std::string equipText;
        std::string unequipText;
        bool currentlyEquipped;
};