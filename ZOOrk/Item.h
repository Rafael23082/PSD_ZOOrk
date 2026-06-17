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
        
        void addItem(std::shared_ptr<Item>);
        void clearContents();
        std::vector<std::shared_ptr<Item>> getContents();

        bool isTakeable();
        bool isEquippable();

        void registerReaction(const std::string&, ReactionCallback);
        bool canReactWith(const std::string&);
        void react(const std::string&, GameState&, Player*);

        void setTakeGuard(std::function<bool(Player*)> guard);
        bool canPlayerTake(Player* player);

    protected:
        std::shared_ptr<Command> useCommand;
        std::vector<std::shared_ptr<Item>> contents;
        std::unordered_map<std::string, ReactionCallback> reactions;
        bool takeable;
        bool equippable;
        std::function<bool(Player*)> takeGuard = nullptr;
};

#endif //ZOORK_ITEM_H
