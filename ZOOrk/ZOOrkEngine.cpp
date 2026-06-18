//
// Created by Richard Skarbez on 5/7/23.
//

#include "ZOOrkEngine.h"
#include <vector>
#include <utility>
#include <algorithm>
#include "Door.h"
#include <memory>
#include "NPC.h"
#include "EquippableItem.h"
#include "ContainerItem.h"
#include "InteractiveDevice.h"

ZOOrkEngine::ZOOrkEngine(std::shared_ptr<Room> start, std::shared_ptr<GameState> gameState) {
    player = Player::instance();
    player->setCurrentRoom(start.get());
    player->getCurrentRoom()->enter();
    this->gameState = gameState;
}

void ZOOrkEngine::run() {
    while (!gameOver) {
        std::cout << "> ";

        std::string input;
        std::getline(std::cin, input);
        std::vector<std::string> words = tokenizeString(input);

        if (words.empty()) {
            continue;
        }

        std::string command = words[0];
        std::vector<std::string> arguments(words.begin() + 1, words.end());

        if (command == "go") {
            handleGoCommand(arguments);
        } else if ((command == "look") || (command == "inspect")) {
            handleLookCommand(arguments);
        } else if ((command == "take") || (command == "get")) {
            handleTakeCommand(arguments);
        } else if (command == "drop") {
            handleDropCommand(arguments);
        } else if (command == "search") {
            handleSearchCommand(arguments);
        } else if (command == "examine") {
            handleExamineCommand(arguments);
        } else if (command == "ask") {
            handleAskCommand(arguments);
        } else if (command == "use") {
            handleUseCommand(arguments);
        } else if (command == "equip") {
            handleEquipCommand(arguments);
        } else if (command == "unequip") {
            handleUnequipCommand(arguments);
        } else if (command == "help") {
            handleHelpCommand();
        } else if (command == "quit") {
            handleQuitCommand(arguments);
        } else {
            std::cout << "I don't understand that command.\n";
        }
    }
}

bool ZOOrkEngine::validateArguments(std::vector<std::string> args, std::string prompt) {
    if (args.empty()) {
        std::cout << prompt << "\n\n";
        return false;
    }
    return true;
}

void ZOOrkEngine::handleGoCommand(std::vector<std::string> arguments) {
    std::string direction;

    if (!validateArguments(arguments, "Where do you want to go?")){
        return;
    }

    if (arguments[0] == "n" || arguments[0] == "north") {
        direction = "north";
    } else if (arguments[0] == "s" || arguments[0] == "south") {
        direction = "south";
    } else if (arguments[0] == "e" || arguments[0] == "east") {
        direction = "east";
    } else if (arguments[0] == "w" || arguments[0] == "west") {
        direction = "west";
    } else if (arguments[0] == "u" || arguments[0] == "up") {
        direction = "up";
    } else if (arguments[0] == "d" || arguments[0] == "down") {
        direction = "down";
    } else {
        direction = arguments[0];
    }

    Room* currentRoom = player->getCurrentRoom();
    auto passage = currentRoom->getPassage(direction);

    Room* nextRoom = passage->getTo();
    if (nextRoom->getName() == "dark_crawlspace" || nextRoom->getName() == "grue_lair") {
        if (!player->hasStatusEffect(StatusEffect::EffectType::ILLUMINATING)) {
            triggerLoss("darkness");
            return;
        }
    }

    if (nextRoom->getName() == "grue_lair") {
        if (!gameState->trapCrafted) {
            std::cout << "----------------------------------------------------------------------\n"
                    << "In the center of the room, a massive, shifting mass of razor-sharp shadows\n"
                    << "hisses and recoils from the heat. It glares at you from the dark corners.\n\n"
                    << "It won't strike as long as your light stays bright, but you realize with horror:\n"
                    << "You have nothing down here to kill it or distract it. You are completely stuck.\n"
                    << "----------------------------------------------------------------------\n\n";
        } else {
            std::cout << "The mass of shadows looms before you. You have the thermite-bait ready in your pack...\n\n";
        }
    }

    Door* door = dynamic_cast<Door*>(passage.get());
    if (door) {
        if (door->getIsDoorLocked()) {
            std::shared_ptr<Item> item = player->findItem(door->getRequiredItem()->getName());

            bool unlockSuccessful = door->attemptUnlock(item);
            if (!unlockSuccessful) return;
        }
    }

    player->setCurrentRoom(nextRoom);
    passage->enter();
}

void ZOOrkEngine::handleLookCommand(std::vector<std::string> arguments) {
    Room* currentRoom = player->getCurrentRoom();

    if (!validateArguments(arguments, currentRoom->getDescription())){
        return;
    }else{
        std::string target = arguments[0];
        if (arguments[0] == "at"){
            if (arguments.size() > 1){
                target = arguments[1];
            }else{
                std::cout << "Look at what?\n\n";
                return;
            }
        }

        std::shared_ptr<Item> item = player->findItem(target);

        if (item == nullptr){
            item = currentRoom->getItem(target);
        }
        
        if (item != nullptr){
            std::cout << item->getDescription() << "\n\n";
        }else{
            std::cout << "You don't see a " << target << " here." << "\n\n";
        }

        return;
    }
}

void ZOOrkEngine::handleTakeCommand(std::vector<std::string> arguments) {
    if (!validateArguments(arguments, "What do you want to take?")){
        return;
    }

    std::string target = arguments[0];
    Room* currentRoom = player->getCurrentRoom();
    
    std::shared_ptr<Item> item = currentRoom->getItem(target); 

    if (item == nullptr) {
        std::cout << "There is no " << target << " here.\n\n";
        return;
    }

    if (!item->canPlayerTake(player)) {
        return;
    }

    std::shared_ptr<Item> takenItem = currentRoom->retrieveItem(target); 
    
    if (takenItem != nullptr) {
        player->addItem(takenItem);
        std::cout << "You managed to lift and take the " << takenItem->getName() << ".\n\n";
    }
    return;
}

void ZOOrkEngine::handleDropCommand(std::vector<std::string> arguments) {
    if (!validateArguments(arguments, "What do you want to drop?")){
        return;
    }

    std::string target = arguments[0];
    Room* currentRoom = player->getCurrentRoom();
    std::shared_ptr<Item> droppedItem = player->removeItem(target);

    if (droppedItem == nullptr) {
        std::cout << "You don't have a " << target << ".\n\n";
        return;
    }

    currentRoom->addItem(droppedItem);

    std::cout << "You dropped the " << target << ".\n\n";

    return;
}

void ZOOrkEngine::handleSearchCommand(std::vector<std::string> arguments){
    if (!validateArguments(arguments, "What do you want to search?")){
        return;
    }

    std::string target = arguments[0];

    Room* currentRoom = player->getCurrentRoom();
    std::shared_ptr<Item> item = currentRoom->getItem(target);

    if (item != nullptr){
        auto container = std::dynamic_pointer_cast<ContainerItem>(item);
        if (container == nullptr) {
            std::cout << "The " << item->getName() << " cannot hold anything inside it.\n\n";
            return;
        }
        std::vector<std::shared_ptr<Item>> items = container->getContents();
        if (items.empty()) {
            std::cout << "There is nothing inside the " << container->getName() << ".\n";
        } else {
            if (container->getName() == "safe"){
                if (!gameState->safePasswordKnown) {
                    std::cout << "The safe is locked tightly by an electronic keypad. You don't know the combination.\n\n";
                    return;
                }
                std::cout << "Recalling the code '7392' from the server logs, you punch the numbers into the keypad.\n";
            }
            std::cout << "Inside the " << container->getName() << " you find:\n";

            for (std::shared_ptr<Item> containedItem : items) {
                std::cout << "  - " << containedItem->getName() << "\n";
                currentRoom->addItem(containedItem);
            }
            container->clearContents();
        }
    }else{
        std::cout << "You don't see a " << target << " here." << "\n";
    }
    std::cout << "\n";
}

void ZOOrkEngine::handleExamineCommand(std::vector<std::string> arguments){
    if (!validateArguments(arguments, "What do you want to examine?")){
        return;
    }

    std::string target = arguments[0];

    Room* currentRoom = player->getCurrentRoom();
    auto npc = currentRoom->getNPC();

    if (npc != nullptr){
        if (target == npc->getAlias()){
            if (npc->getState() == CharacterState::Hidden) {
                npc->setState(CharacterState::Hostile);
                std::cout << "You focus your attention on the " << target << "...\n";
                std::cout << "The shadows pull back, revealing " << npc->getName() << "!\n";
                std::cout << npc->getName() << " snaps toward you and blurts out:\n";
                std::cout << "\"" << npc->handleAskAbout("greeting") << "\"\n\n";
            }
            return;
        }
    }
}

void ZOOrkEngine::handleAskCommand(std::vector<std::string> arguments){
    if (!validateArguments(arguments, "What do you want to ask?")){
        return;
    }

    std::string targetCharacter = arguments[0];

    auto currentRoom = player->getCurrentRoom();
    auto npc = currentRoom->getNPC();

    if (npc == nullptr) {
        std::cout << "There is no one here named \"" << targetCharacter << "\" to talk to.\n\n";
        return;
    }

    if (targetCharacter != npc->getName()) {
        std::cout << "There is no one here named \"" << targetCharacter << "\".\n\n";
        return;
    }

    if (arguments.size() < 3 || arguments[1] != "about") {
        std::cout << "What exactly did you want to ask " << npc->getName() << " about?\n\n";
        std::cout << "Format: ASK " << targetCharacter << " ABOUT <topic>\n\n";
        return;
    }

    std::string topic = arguments[2];
    std::string response = npc->handleAskAbout(topic);
    std::cout << response << "\n\n";
}

void ZOOrkEngine::handleGrueInteraction(const std::string& itemName) {
    if (itemName == "thawed-meat") {
        std::cout << "You toss the raw thawed meat toward the shadows. The Grue snaps it up instantly,\n"
                  << "swallowing it in one bite. It licks its jaws and turns back to you, still hungry.\n"
                  << "It didn't do anything to stop it. You need something more dangerous than just food.\n\n";
        return;
    }
    
    if (itemName == "thermite-bait") {
        std::cout << "Keeping your light source raised high with one hand, you use your free hand\n"
                  << "to hurl the heavy, foul-smelling thermite-bait directly at the mass of shadows.\n\n"
                  << "The Grue freezes. Its multi-faceted eyes track the scent of the meat through the air.\n"
                  << "With a horrific tearing sound, it lunges forward and begins greedily snapping\n"
                  << "its jaws around the chemical-soaked payload, completely distracted!\n\n"
                  << "==> The Grue is distracted! The bait is exposed! You need to IGNITE it!\n\n";

        gameState->grueBaited = true;
        player->removeItem("thermite-bait");
        return;
    }
    
    if (itemName == "lighter") {
        if (!gameState->grueBaited) {
            std::cout << "You try to approach the entity with just your lighter, but it lashes out aggressively,\n"
                      << "forcing you back into the defensive perimeter of your light. It's moving too fast.\n"
                      << "You need to distract it with something first!\n\n";
            return;
        }

        std::cout << "You step forward, extending the vintage Zippo toward the feast.\n"
                  << "The open flame touches the exposed chemical slurry sticking out of the meat.\n\n"
                  << "Instantly, the magnesium catches. A blinding, roaring pillar of white-hot\n"
                  << "chemical fury erupts in the center of the subterranean room, burning at thousands\n"
                  << "of degrees. \n\n"
                  << "The Grue screeches a deafening, metallic wail as the shadows are permanently\n"
                  << "vaporized by the intense heat and light. The oppressive weight lifts from the air.\n"
                  << "The school is finally safe.\n"
                  << "======================================================================\n"
                  << "            CONGRATULATIONS! YOU HAVE ESCAPED THE DARKNESS!            \n"
                  << "======================================================================\n\n";

        gameOver = true;
        return;
    }

    std::cout << "Using the " << itemName << " on the Grue has no effect. It just growls at you.\n\n";
}

void ZOOrkEngine::handleUseCommand(std::vector<std::string> arguments) {
    if (arguments.size() < 3 || arguments[1] != "on") {
        std::cout << "Usage: use <item> on <target>\n\n";
        return;
    }

    std::string itemName = arguments[0];
    std::string targetName = arguments[2];

    std::shared_ptr<Item> item = player->findItem(itemName);
    if (!item) {
        std::cout << "You don't have a " << itemName << ".\n\n";
        return;
    }

    Room* currentRoom = player->getCurrentRoom();

    if (targetName == "grue"){
        handleGrueInteraction(itemName);
        return;
    }

    std::shared_ptr<Item> target = currentRoom->getItem(targetName);
    
    if (!target) {
        std::cout << "There is no " << targetName << " here.\n\n";
        return;
    }

    auto targetItem = std::dynamic_pointer_cast<InteractiveDevice>(target);
    if (!targetItem) {
        std::cout << "The " << target->getName()
                << " doesn't seem to be something you can interact with.\n\n";
        return;
    }

    if (targetItem->canReactWith(itemName)) {
        targetItem->react(itemName, *gameState, player);        
    } else {
        std::cout << "Nothing happens. Using the " << itemName 
                  << " on the " << targetName << " doesn't seem to work.\n\n";
    }
}

void ZOOrkEngine::handleEquipCommand(std::vector<std::string> arguments) {
    if (!validateArguments(arguments, "What do you want to equip?")){
        return;
    }

    std::string itemName = arguments[0];

    std::shared_ptr<Item> item = player->findItem(itemName);
    if (!item) {
        std::cout << "You don't have a " << itemName << " in your inventory.\n\n";
        return;
    }

    auto equippableItem = std::dynamic_pointer_cast<EquippableItem>(item);

    if (!equippableItem) {
        std::cout << "You can't hold the " << itemName << " ready. It's better left in your pack.\n\n";
        return;
    }

    if (equippableItem->isEquipped()) {
        std::cout << "You already have the " << itemName << " equipped!\n\n";
        return;
    }

    if (player->hasActiveEquipment()) {
        auto oldItem = std::dynamic_pointer_cast<EquippableItem>(player->getActiveEquipment());
        if (oldItem) {
            std::cout << "(Unequipping " << oldItem->getName() << " to make room...)\n";
            oldItem->unequip(*gameState, player);
        }
    }

    equippableItem->equip(*gameState, player);
    player->setEquippedItem(equippableItem);
}

void ZOOrkEngine::handleUnequipCommand(std::vector<std::string> arguments) {
    if (!validateArguments(arguments, "What do you want to unequip?")){
        return;
    }

    std::string itemName = arguments[0];

    if (!player->hasActiveEquipment()) {
        std::cout << "You aren't equipping anything right now.\n\n";
        return;
    }

    auto currentlyEquipped = player->getActiveEquipment();
    if (currentlyEquipped->getName() != itemName) {
        std::cout << "You don't have the " << itemName << " equipped.\n\n";
        return;
    }

    auto equippableItem = std::dynamic_pointer_cast<EquippableItem>(currentlyEquipped);
    if (equippableItem) {
        equippableItem->unequip(*gameState, player);
    }
    player->setEquippedItem(nullptr);
}

void ZOOrkEngine::handleHelpCommand() {
    std::cout << "\n========================== ZOOrk Help Menu ==========================\n";
    std::cout << "Welcome to ZOOrk! Here are the commands available to you:\n\n";
    std::cout << "  go <direction>         - Move north, south, east, west, up, or down.\n";
    std::cout << "                           (Shortcuts: n, s, e, w, u, d)\n";
    std::cout << "  look / inspect         - Look around the current room.\n";
    std::cout << "  look [at] <item>       - Examine a specific item in your inventory or the room.\n";
    std::cout << "  take / get <item>      - Pick up an item from the room.\n";
    std::cout << "  drop <item>            - Drop an item from your inventory into the room.\n";
    std::cout << "  search <container>     - Look inside containers (like boxes or chests).\n";
    std::cout << "  examine <target>       - Closely inspect hidden areas or creatures.\n";
    std::cout << "  ask <NPC> about <topic>- Talk to characters you encounter.\n";
    std::cout << "  use <item> on <target> - Interact with environmental elements using items.\n";
    std::cout << "  help                   - Display this menu.\n";
    std::cout << "  quit                   - Exit the game.\n";
    std::cout << "=====================================================================\n\n";
}

void ZOOrkEngine::triggerLoss(std::string cause) {
    gameOver = true;
    std::cout << "\n======================================================================\n";
    
    if (cause == "darkness") {
        std::cout << "The ambient light dies out completely. Darkness suffocates the room.\n"
                  << "You freeze. You can hear a chaotic, frantic scratching within the walls...\n"
                  << "It doesn't stalk you like an animal. It moves *with* the shadows.\n\n"
                  << "Before you can even strike a match, cold, razor-sharp claws clamp over \n"
                  << "your throat from the blackness. Your breath cuts short.\n\n"
                  << "Vance's words echo in your head: 'If your light dies, you are already dead.'\n";
    } 
    else if (cause == "grue_attack") {
        std::cout << "The shadows twist violently as a massive, formless shape lunges from the boiler lines.\n"
                  << "Without a burning heat source or proper bait to distract it, you are entirely defenseless.\n"
                  << "The entity tears through the dark, dragging you screaming down into the deep vents.\n";
    }

    std::cout << "\n======================================================================\n"
              << "                             GAME OVER                                \n"
              << "======================================================================\n"
              << "Type 'restart' to try again or 'quit' to exit the school.\n\n";
}

void ZOOrkEngine::handleQuitCommand(std::vector<std::string> arguments) {
    std::string input;
    std::cout << "Are you sure you want to QUIT?\n> ";
    std::cin >> input;
    std::string quitStr = makeLowercase(input);

    if (quitStr == "y" || quitStr == "yes") {
        gameOver = true;
    }
}

std::vector<std::string> ZOOrkEngine::tokenizeString(const std::string &input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, ' ')) {
        tokens.push_back(makeLowercase(token));
    }

    return tokens;
}

std::string ZOOrkEngine::makeLowercase(std::string input) {
    std::string output = std::move(input);
    std::transform(output.begin(), output.end(), output.begin(), ::tolower);

    return output;
}