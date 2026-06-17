//
// Created by Richard Skarbez on 5/7/23.
//

#include "Player.h"

Player *Player::playerInstance = nullptr;

void Player::setCurrentRoom(Room* room) {
    currentRoom = room;
}

Room* Player::getCurrentRoom() const {
    return currentRoom;
}

void Player::setEquippedItem(std::shared_ptr<Item> item) {
    equippedItem = item;
}

std::shared_ptr<Item> Player::getActiveEquipment() {
    return equippedItem;
}

bool Player::hasActiveEquipment() {
    return equippedItem != nullptr;
}