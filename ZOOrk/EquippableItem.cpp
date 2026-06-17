#include "EquippableItem.h"
#include "Player.h"
#include <utility>

EquippableItem::EquippableItem(const std::string &n, const std::string &d, StatusEffect::EffectType effect, std::string eText, std::string uText): Item(n, d, true, true), grantedEffect(effect), equipText(std::move(eText)), unequipText(std::move(uText)), currentlyEquipped(false) {}

bool EquippableItem::isEquipped() { 
    return currentlyEquipped; 
}

void EquippableItem::setEquipped(bool status) {
    currentlyEquipped = status; 
}

void EquippableItem::equip(GameState& gameState, Player* player) {
    currentlyEquipped = true;
    player->addStatusEffect(grantedEffect);
    
    if (!equipText.empty()) {
        std::cout << equipText << "\n\n";
    } else {
        std::cout << "You equip the " << getName() << ".\n\n";
    }
}

void EquippableItem::unequip(GameState& gameState, Player* player) {
    currentlyEquipped = false;
    player->removeStatusEffect(grantedEffect);
    
    if (!unequipText.empty()) {
        std::cout << unequipText << "\n\n";
    } else {
        std::cout << "You unequip the " << getName() << ".\n\n";
    }
}