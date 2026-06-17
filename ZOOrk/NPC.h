#pragma once
#include <unordered_map>
#include "Character.h"
#include <string>


enum class CharacterState { Hidden, Hostile, Cooperative };

struct Dialogue {
    std::string responseText;
};

class NPC : public Character {
    public:
        NPC(const std::string& name, const std::string& description, const std::string& alias, CharacterState initialState);
        std::string getAlias();
        CharacterState getState();
        void setState(CharacterState newState);
        void addDialogueTopic(const std::string& topic, const std::string& text);
        std::string handleAskAbout(const std::string& topic);

    private:
        std::string keywordAlias;
        CharacterState currentState;
        std::unordered_map<std::string, Dialogue> dialogueTree;
};