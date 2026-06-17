//
// Created by Richard Skarbez on 5/7/23.
//

#include "Item.h"
#include <memory>
#include <utility>
#include "Player.h"

Item::Item(const std::string &n, const std::string &d, const bool &t, const bool &e)
    : GameObject(n, d), takeable(t), equippable(e), useCommand(std::make_shared<NullCommand>()) {}

Item::Item(const std::string &n, const std::string &d, std::shared_ptr<Command> c, const bool &t, const bool &e) 
    : GameObject(n, d), takeable(t), equippable(e), useCommand(std::move(c)) {}

void Item::use() {
    useCommand->execute();
}

void Item::setUseCommand(std::shared_ptr<Command> c) {
    useCommand = c;
}

void Item::addItem(std::shared_ptr<Item> item) {
    contents.push_back(item);
}

void Item::clearContents() {
    contents.clear();
}

bool Item::isTakeable(){
    return takeable;
}

bool Item::isEquippable(){
    return equippable;
}

std::vector<std::shared_ptr<Item>> Item::getContents(){
    return contents;
}

void Item::registerReaction(const std::string& incomingItemName, ReactionCallback callback) {
    reactions[incomingItemName] = callback;
}

bool Item::canReactWith(const std::string& incomingItemName) {
    return reactions.find(incomingItemName) != reactions.end();
}

void Item::react(const std::string& incomingItemName, GameState& gameState, Player* player) {
    if (canReactWith(incomingItemName)) {
        reactions[incomingItemName](gameState, player);
    }
}

void Item::setTakeGuard(std::function<bool(Player*)> guard) {
    takeGuard = guard;
}

bool Item::canPlayerTake(Player* player) {
    if (!takeable) {
        return false;
    }

    if (takeGuard) {
        return takeGuard(player);
    }
    return true;
}