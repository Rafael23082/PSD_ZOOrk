#include <unordered_map>
#include "Character.h"
#include <string>
#include "NPC.h"

NPC::NPC(const std::string& name, const std::string& description, const std::string& alias, CharacterState initialState): Character(name, description), keywordAlias(alias), currentState(initialState) {}

std::string NPC::getAlias(){
    return keywordAlias;
};

CharacterState NPC::getState(){
    return currentState;
};

void NPC::setState(CharacterState newState){
    currentState = newState;
};


void NPC::addDialogueTopic(const std::string& topic, const std::string& text){
    dialogueTree[topic] = { text };
}

std::string NPC::handleAskAbout(const std::string& topic){
    if (currentState == CharacterState::Hidden) {
        return "You can't talk to someone hidden in the dark.";
    }
    if (dialogueTree.find(topic) != dialogueTree.end()) {
        return dialogueTree[topic].responseText;
    }
    return getName() + " doesn't know anything about that.";
}