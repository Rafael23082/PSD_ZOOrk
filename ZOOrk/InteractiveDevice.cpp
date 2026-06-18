#include "InteractiveDevice.h"


InteractiveDevice::InteractiveDevice(const std::string& n, const std::string& d): Item(n, d, false) {}

void InteractiveDevice::registerReaction(const std::string& item, ReactionCallback cb) { 
    reactions[item] = cb; 
}

void InteractiveDevice::react(const std::string& item, GameState& gs, Player* p) {
    if (reactions.count(item)) reactions[item](gs, p);
}

bool InteractiveDevice::canReactWith(const std::string& item){
    return reactions.find(item) != reactions.end();
}