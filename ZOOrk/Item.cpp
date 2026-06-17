//
// Created by Richard Skarbez on 5/7/23.
//

#include "Item.h"
#include <memory>
#include <utility>
#include "Player.h"

Item::Item(const std::string &n, const std::string &d, const bool &t): GameObject(n, d), useCommand(std::make_shared<NullCommand>()) {
    if (t){
        addTag("takeable");
    }
}

Item::Item(const std::string &n, const std::string &d, std::shared_ptr<Command> c, const bool &t) : GameObject(n, d), useCommand(std::move(c)) {
    if (t){
        addTag("takeable");
    }
}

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

std::vector<std::shared_ptr<Item>> Item::getContents(){
    return contents;
}

void Item::addTag(const std::string& tag) { 
    tags.insert(tag); 
}

void Item::removeTag(const std::string& tag) { 
    tags.erase(tag); 
}

bool Item::hasTag(const std::string& tag) {
    return tags.find(tag) != tags.end(); 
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