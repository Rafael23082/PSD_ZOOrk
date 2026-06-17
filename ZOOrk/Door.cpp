#include "Door.h"
#include <memory>
#include "Passage.h"

Door::Door(const std::string& name, const std::string& description, Room* from, Room* to, std::shared_ptr<Item> keyItem, std::shared_ptr<GameState> gameState, bool locked): Passage(name, description, from, to), requiredItem(keyItem), gameState(gameState), isLocked(locked){};

std::shared_ptr<Item> Door::getRequiredItem(){
    return requiredItem;
}

bool Door::attemptUnlock(std::shared_ptr<Item> playerItem) {

    if (!gameState->powerRestored) {
        std::cout << "The electronic lock has no power.\n\n";
        return false;
    }

    if (playerItem && requiredItem && playerItem->getName() == requiredItem->getName()) {
        isLocked = false;

        std::cout << "You unlocked the " << name << " using " << playerItem->getName() << ".\n\n";
        return true;
    }

    std::cout << "The door remains locked.\n\n";
    return false;
}

void Door::createDoor(Room* from, Room* to, const std::string& direction, const std::string& name, const std::string& description, std::shared_ptr<Item> keyItem, std::shared_ptr<GameState> gameState, bool bidirectional, bool locked) {
    auto door = std::make_shared<Door>(name, description, from, to, keyItem, gameState, locked);

    from->addPassage(direction, door);

    if (bidirectional) {
        auto reverseDoor = std::make_shared<Door>(
            name,
            description,
            to,
            from,
            keyItem,
            gameState,
            locked
        );

        to->addPassage(oppositeDirection(direction), reverseDoor);
    }
}

bool Door::getIsDoorLocked(){
    return isLocked;
}