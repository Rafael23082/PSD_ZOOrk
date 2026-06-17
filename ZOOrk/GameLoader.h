#pragma once
#include <memory>
#include <unordered_map>
#include <string>
#include "Room.h"
#include "GameState.h"

class GameLoader {
public:
    GameLoader() = default;

    std::shared_ptr<Room> loadGame(std::shared_ptr<GameState> gameState);

private:
    std::unordered_map<std::string, std::shared_ptr<Room>> roomRegistry;

    void initRooms();
    void initPassages();
    void initItems();
    void initNPCs();
    void initDoors(std::shared_ptr<GameState> gameState);
};