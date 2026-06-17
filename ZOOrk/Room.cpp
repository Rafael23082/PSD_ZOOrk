//
// Created by Richard Skarbez on 5/7/23.
//

#include "NullPassage.h"
#include "Room.h"
#include <utility>
#include "Item.h"
#include "NPC.h"

Room::Room(const std::string &n, const std::string &d) : Location(n, d) {
    enterCommand = std::make_shared<RoomDefaultEnterCommand>(this);
}

Room::Room(const std::string &n, const std::string &d, std::shared_ptr<Command> c) : Location(n, d, std::move(c)) {}

void Room::addPassage(const std::string &direction, std::shared_ptr<Passage> p) {
    passageMap[direction] = std::move(p);
}

void Room::removePassage(const std::string &direction) {
    if (passageMap.find(direction) != passageMap.end()) {
        passageMap.erase(direction);
    }
}

std::shared_ptr<Passage> Room::getPassage(const std::string &direction) {
    if (passageMap.find(direction) != passageMap.end()) {
        return passageMap[direction];
    } else {
        std::cout << "It is impossible to go " << direction << "!\n";
        return std::make_shared<NullPassage>(this);
    }
}

void Room::addItem(std::shared_ptr<Item> item){
    if (item != nullptr) {
        items.push_back(item);
    }
}

std::shared_ptr<Item> Room::getItem(const std::string& itemName) {
    for (std::shared_ptr<Item> item : items) {
        if (item->getName() == itemName) {
            return item;
        }
    }
    return nullptr; 
}

std::shared_ptr<Item> Room::retrieveItem(const std::string& itemName) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if ((*it)->getName() == itemName) {
            std::shared_ptr<Item> foundItem = *it;
            items.erase(it);
            return foundItem;
        }
    }
    return nullptr;
}

void Room::setNPC(std::shared_ptr<NPC> npc) {
    roomNPC = npc;
}

std::shared_ptr<NPC> Room::getNPC(){
    return roomNPC;
}