@echo off
g++ Character.cpp GameObject.cpp Item.cpp Location.cpp main.cpp NullCommand.cpp NullPassage.cpp NullRoom.cpp Passage.cpp PassageDefaultEnterCommand.cpp Player.cpp Room.cpp RoomDefaultEnterCommand.cpp ZOOrkEngine.cpp NPC.cpp Door.cpp GameLoader.cpp StatusEffect.cpp EquippableItem.cpp ContainerItem.cpp InteractiveDevice.cpp -o zoork.exe
echo Build complete!
pause