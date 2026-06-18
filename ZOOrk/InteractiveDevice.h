#pragma once

#include <string>
#include <functional>
#include "GameState.h"
#include "Player.h"
#include <unordered_map>
#include "Item.h"

class InteractiveDevice : public Item {
public:
    using ReactionCallback = std::function<void(GameState&, Player*)>;

    InteractiveDevice(const std::string& n, const std::string& d);

    void registerReaction(const std::string& item, ReactionCallback cb);
    
    bool canReactWith(const std::string& item);

    void react(const std::string& item, GameState& gs, Player* p);

protected:
    std::unordered_map<std::string, ReactionCallback> reactions;
};