//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_PLAYER_H
#define ZOORK_PLAYER_H

#include "Character.h"
#include "Location.h"
#include "NullRoom.h"
#include "StatusEffect.h"

class Character;
class Room;
class NullRoom;

class Player : public Character {
    public:
        static Player *instance() {
            if (!playerInstance) {
                playerInstance = new Player();
            }
            return Player::playerInstance;
        }

        void setCurrentRoom(Room*);

        Room* getCurrentRoom() const;

        Player(const Player &) = delete;

        Player &operator=(const Player &) = delete;

        void setEquippedItem(std::shared_ptr<Item> item);
    
        std::shared_ptr<Item> getActiveEquipment();

        bool hasActiveEquipment();

    private:
        static Player *playerInstance;
        Room* currentRoom;
        std::shared_ptr<Item> equippedItem = nullptr;

        Player() : Character("You", "You are a person, alike in dignity to any other, but uniquely you."),
                currentRoom(new NullRoom()) {}
    };

#endif //ZOORK_PLAYER_H
