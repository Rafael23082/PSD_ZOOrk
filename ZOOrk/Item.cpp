//
// Created by Richard Skarbez on 5/7/23.
//

#include "Item.h"
#include <memory>
#include <utility>
#include "Player.h"

Item::Item(const std::string &n, const std::string &d, const bool &t, const bool &e)
    : GameObject(n, d), takeable(t), useCommand(std::make_shared<NullCommand>()) {}

Item::Item(const std::string &n, const std::string &d, std::shared_ptr<Command> c, const bool &t, const bool &e) 
    : GameObject(n, d), takeable(t), useCommand(std::move(c)) {}

void Item::use() {
    useCommand->execute();
}

void Item::setUseCommand(std::shared_ptr<Command> c) {
    useCommand = c;
}

bool Item::isTakeable(){
    return takeable;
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