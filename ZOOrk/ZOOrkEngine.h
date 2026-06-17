//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_ZOORKENGINE_H
#define ZOORK_ZOORKENGINE_H

#include "Player.h"
#include "Location.h"
#include "Passage.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "GameState.h"

class ZOOrkEngine {
public:
    ZOOrkEngine(std::shared_ptr<Room>, std::shared_ptr<GameState>);

    void run();

private:
    bool gameOver = false;
    Player *player;
    std::shared_ptr<GameState> gameState;

    bool validateArguments(std::vector<std::string> args, std::string prompt);

    void handleGoCommand(std::vector<std::string>);

    void handleLookCommand(std::vector<std::string>);

    void handleTakeCommand(std::vector<std::string>);

    void handleDropCommand(std::vector<std::string>);

    void handleQuitCommand(std::vector<std::string>);

    void handleSearchCommand(std::vector<std::string>);    

    void handleExamineCommand(std::vector<std::string>);    

    void handleAskCommand(std::vector<std::string>);    

    void handleEquipCommand(std::vector<std::string>);

    void handleUnequipCommand(std::vector<std::string>);

    void triggerLoss(std::string);

    void handleHelpCommand();

    void handleGrueInteraction(const std::string&);

    void handleUseCommand(std::vector<std::string>);

    static std::vector<std::string> tokenizeString(const std::string&);

    static std::string makeLowercase(std::string);
};

#endif //ZOORK_ZOORKENGINE_H
