//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_ROOM_H
#define ZOORK_ROOM_H

#include "RoomDefaultEnterCommand.h"
#include "Location.h"
#include <map>
#include <vector>
#include <memory>

class Passage;
class Item; 
class NPC;

class Room : public Location {
public:
    Room(const std::string &, const std::string &);

    Room(const std::string &, const std::string &, std::shared_ptr<Command>);

    void addItem(std::shared_ptr<Item>);
//    void removeItem(const std::string&);
    std::shared_ptr<Item> getItem(const std::string&);
    std::shared_ptr<Item> retrieveItem(const std::string&);
//    void addCharacter(Character*);
//    void removeCharacter(const std::string&);
//    Character* getCharacter(const std::string&);

    void addPassage(const std::string &, std::shared_ptr<Passage>);

    void removePassage(const std::string &);

    std::shared_ptr<Passage> getPassage(const std::string &);
    std::shared_ptr<NPC> roomNPC = nullptr;
    void setNPC(std::shared_ptr<NPC> npc);
    std::shared_ptr<NPC> getNPC();

protected:
    std::vector<std::shared_ptr<Item>> items;
//    std::vector<Character*> characters;
    std::map<std::string, std::shared_ptr<Passage>> passageMap;
};


#endif //ZOORK_ROOM_H
