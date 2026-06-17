#pragma once

#include "Passage.h"
#include "Item.h"
#include "GameState.h"
#include <memory>

class Door : public Passage {
public:
    Door(const std::string&, const std::string&, Room*, Room*, std::shared_ptr<Item>, std::shared_ptr<GameState>, bool);

    static void createDoor(Room*, Room*, const std::string&, const std::string&, const std::string&, std::shared_ptr<Item>, std::shared_ptr<GameState>, bool bidirectional = true, bool locked = true);

    bool attemptUnlock(std::shared_ptr<Item>);
    bool getIsDoorLocked();
    std::shared_ptr<Item> getRequiredItem();
private:
    bool isLocked;
    std::shared_ptr<Item> requiredItem;
    std::shared_ptr<GameState> gameState;
};