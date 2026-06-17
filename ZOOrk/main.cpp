#include "RoomDefaultEnterCommand.h"
#include "Passage.h"
#include "Player.h"
#include "Room.h"
#include "ZOOrkEngine.h"
#include <memory>
#include "Item.h"
#include <iostream>
#include "NPC.h"
#include "Door.h"
#include "GameLoader.h"

int main() {
    auto gameState = std::make_shared<GameState>();

    GameLoader loader;
    std::shared_ptr<Room> startRoom = loader.loadGame(gameState);

    ZOOrkEngine zoork(startRoom, gameState);
    zoork.run();

    return 0;
}