//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_ITEM_H
#define ZOORK_ITEM_H

#include "Command.h"
#include "GameObject.h"
#include "NullCommand.h"
#include <memory>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <functional>
#include "GameState.h"
#include "Character.h"
#include <functional>

class Player;

class Item : public GameObject {
    public:
        using ReactionCallback = std::function<void(GameState&, Player*)>;

        Item(const std::string &, const std::string &, const bool & = false, const bool & = false);
        Item(const std::string &, const std::string &, std::shared_ptr<Command>, const bool & = false, const bool & = false);

        virtual void use();
        void setUseCommand(std::shared_ptr<Command>);
        bool isTakeable();

        void setTakeGuard(std::function<bool(Player*)> guard);
        bool canPlayerTake(Player* player);

    protected:
        std::shared_ptr<Command> useCommand;
        bool takeable;
        std::function<bool(Player*)> takeGuard = nullptr;
};

#endif //ZOORK_ITEM_H
