#include "GameLoader.h"
#include "Passage.h"
#include "Item.h"
#include "NPC.h"
#include "Door.h"
#include "Player.h"
#include <memory>
#include "EquippableItem.h"
#include "ContainerItem.h"
#include "InteractiveDevice.h"

std::shared_ptr<Room> GameLoader::loadGame(std::shared_ptr<GameState> gameState) {
    initRooms();
    initPassages();
    initItems();
    initNPCs();
    initDoors(gameState);

    return roomRegistry["main_entrance"];
}

void GameLoader::initRooms() {
    roomRegistry["rusty_bleachers"] = std::make_shared<Room>(
        "rusty_bleachers",
        "You stand atop rusted skeletal bleachers overlooking the sleeping town below.\n"
        "The school looms behind you like a corpse refusing to stay buried.\n"
        "==> EXITS: Double doors lead SOUTH into the gymnasium.\n"
    );

    roomRegistry["gymnasium"] = std::make_shared<Room>(
        "gymnasium",
        "Moonlight spills through broken skylights into a vast, echoing gym.\n"
        "Dense shadows pool in the rafters, and a faint, rhythmic scraping sound shifts up high.\n"
        "A torn hunter-backpack sits near the bleachers, and a heavy rope lies on the floor.\n"
        "==> EXITS: NORTH to rusty bleachers, SOUTH to the band room, EAST through a reinforced electronic door.\n"
    );

    roomRegistry["teachers_lounge"] = std::make_shared<Room>(
        "teachers_lounge",
        "Dust hangs motionless over mold-claimed surfaces. An industrial microwave sits on the counter\n"
        "beside a wall covered with missing person posters.\n"
        "==> EXITS: WEST through the reinforced electronic staff door back to the gymnasium.\n"
    );

    roomRegistry["band_room"] = std::make_shared<Room>(
        "band_room",
        "Dented instruments and music stands litter the floor of this dark crossroads.\n"
        "Every footstep echoes strangely through the abandoned hallway.\n"
        "==> EXITS: NORTH to the gymnasium, WEST to the library, EAST to the trophy room, SOUTH to the main entrance.\n"
    );

    roomRegistry["trophy_room"] = std::make_shared<Room>(
        "trophy_room",
        "Rows of vandalized trophy cases line the walls. In the team photographs, every student face\n"
        "has been scratched out. A dented silver trophy sits completely alone on a central pedestal.\n"
        "A newspaper clipping is taped to the glass.\n"
        "==> EXITS: WEST to the band room.\n"
    );

    roomRegistry["library"] = std::make_shared<Room>(
        "library",
        "Towering bookshelves disappear into pitch blackness. A single emergency light flickers weakly\n"
        "above a reading table holding a yearbook, casting a dim glow over a shimmering feather-cape\n"
        "draped across the back of a chair. A collapsed shelf has exposed a hidden digital wall safe.\n"
        "A chemistry textbook rests on a nearby desk.\n"
        "==> EXITS: EAST to the band room, SOUTH to the computer lab.\n"
    );

    roomRegistry["computer_lab"] = std::make_shared<Room>(
        "computer_lab",
        "Ancient computer terminals sit frozen in time. An old server rack occupies the corner,\n"
        "and an abandoned floppy disk rests near one of the workstations.\n"
        "==> EXITS: NORTH to the library.\n"
    );

    roomRegistry["main_entrance"] = std::make_shared<Room>(
        "main_entrance",
        "The ruined main lobby of the school. The exit doors behind you are completely barred shut.\n"
        "A shredded varsity jacket hangs from the staircase railing, and a hunter-journal lies nearby.\n"
        "==> EXITS: NORTH to band room, WEST to cafeteria, EAST to nurse's office, SOUTH to janitor's closet.\n"
        "           A crumbling concrete staircase leads DOWN into the boiler room.\n"
    );

    roomRegistry["janitors_closet"] = std::make_shared<Room>(
        "janitors_closet",
        "A cramped space reeking of industrial chemicals. Thick, oily black sludge coats the floorboards.\n"
        "A heavy steel toolbox rests precariously on a high shelf.\n"
        "==> EXITS: NORTH to the main entrance.\n"
    );

    roomRegistry["cafeteria"] = std::make_shared<Room>(
        "cafeteria",
        "A maze of overturned lunch tables fills the room. An industrial kitchen freezer stands partially open.\n"
        "To the right, a reinforced steel storage pantry emits a faint, rhythmic tapping sound.\n"
        "==> EXITS: EAST to the main entrance.\n"
    );

    roomRegistry["nurses_office"] = std::make_shared<Room>(
        "nurses_office",
        "A moth-eaten cot rests beneath a faded anatomy chart. Medical supplies lie scattered across\n"
        "the floor tiles, and a medical-report sits on an unlocked cabinet. A roll of gauze rests nearby.\n"
        "An industrial respirator mask hangs from a wall hook beside a yellow hazardous-materials poster.\n"
        "==> EXITS: WEST to the main entrance.\n"
    );

    roomRegistry["boiler_room"] = std::make_shared<Room>(
        "boiler_room",
        "Massive, vibrating pipes snake along the ceiling. A claw-marked furnace dominates the chamber,\n"
        "and an empty fusebox hangs open on the wall near a section of scratched graffiti.\n"
        "==> EXITS: UP to the main entrance, DOWN into a deep maintenance corridor.\n"
    );

    roomRegistry["student_records"] = std::make_shared<Room>(
        "student_records",
        "Rows of rusting filing cabinets stretch into the darkness. Stacks of missing-person-files,\n"
        "a principal-note, an old evacuation-report, and a faded maintenance map litter a desk.\n"
        "==> EXITS: EAST to the Science Lab.\n"
    );

    roomRegistry["science_lab"] = std::make_shared<Room>(
        "science_lab",
        "Broken laboratory glassware crunches under your boots. A chalkboard contains dusty instructions,\n"
        "and burned-notes are scattered near a heavy central synthesis-bench.\n"
        "An erratic silhouette paces nervously in the shadows behind the workstation.\n"
        "==> EXITS: WEST to student records, EAST through an iron security door, SOUTH to Detention.\n"
        "           A reinforced chemical cage door leads WEST into Chemical Storage.\n"
    );

    roomRegistry["chem_storage"] = std::make_shared<Room>(
        "chem_storage",
        "Corrosive and toxic warning labels cover every storage rack. Inside an electronic locking\n"
        "chemical cage, several hazardous fluid containers are safely secured.\n"
        "==> EXITS: EAST through the chemical cage door back to the Science Lab.\n"
    );

    roomRegistry["principals_office"] = std::make_shared<Room>(
        "principals_office",
        "An imposing administrative office preserved in an eerie, frozen stillness. A massive oak desk\n"
        "holds an old mechanical tape-recorder and a small metallic vintage lighter.\n"
        "==> EXITS: WEST through the iron security door back to the Science Lab.\n"
    );

    roomRegistry["detention_room"] = std::make_shared<Room>(
        "detention_room",
        "Desks carved with graffiti sit abandoned beneath a flickering bulb. A loose floor tile nearby\n"
        "reveals a open utility-chute plunging straight down into the foundations.\n"
        "==> EXITS: NORTH to the Science Lab, DOWN into the utility chute.\n"
    );

    roomRegistry["dark_crawlspace"] = std::make_shared<Room>(
        "dark_crawlspace",
        "Narrow, freezing maintenance tunnels twist suffocatingly through the foundations.\n"
        "Without an active light source, the absolute darkness here would swallow you whole.\n"
        "==> EXITS: SOUTH leads even deeper into a massive underground cavern.\n"
    );

    roomRegistry["grue_lair"] = std::make_shared<Room>(
        "grue_lair",
        "A vast, subterranean cavern stretching far beyond the reach of your light.\n"
        "The floor is heavily littered with splintered bones and torn clothing.\n"
        "Somewhere in the heavy shadows ahead, a massive shape shifts.\n"
        "==> EXITS: NORTH leads back up to the maintenance crawlspace.\n"
    );
}

void GameLoader::initPassages() {
    Passage::createBasicPassage(roomRegistry["rusty_bleachers"].get(), roomRegistry["gymnasium"].get(), "south", true);
    Passage::createBasicPassage(roomRegistry["gymnasium"].get(), roomRegistry["band_room"].get(), "south", true);
    Passage::createBasicPassage(roomRegistry["band_room"].get(), roomRegistry["library"].get(), "west", true);
    Passage::createBasicPassage(roomRegistry["library"].get(), roomRegistry["computer_lab"].get(), "south", true);
    Passage::createBasicPassage(roomRegistry["band_room"].get(), roomRegistry["trophy_room"].get(), "east", true);
    Passage::createBasicPassage(roomRegistry["band_room"].get(), roomRegistry["main_entrance"].get(), "south", true);
    Passage::createBasicPassage(roomRegistry["main_entrance"].get(), roomRegistry["cafeteria"].get(), "west", true);
    Passage::createBasicPassage(roomRegistry["main_entrance"].get(), roomRegistry["nurses_office"].get(), "east", true);
    Passage::createBasicPassage(roomRegistry["main_entrance"].get(), roomRegistry["janitors_closet"].get(), "south", true);
    Passage::createBasicPassage(roomRegistry["main_entrance"].get(), roomRegistry["boiler_room"].get(), "down", true);
    Passage::createBasicPassage(roomRegistry["boiler_room"].get(), roomRegistry["science_lab"].get(), "down", true);
    Passage::createBasicPassage(roomRegistry["science_lab"].get(), roomRegistry["student_records"].get(), "west", true);
    Passage::createBasicPassage(roomRegistry["science_lab"].get(), roomRegistry["detention_room"].get(), "south", true);
    Passage::createBasicPassage(roomRegistry["principals_office"].get(), roomRegistry["detention_room"].get(), "west", false);
    Passage::createBasicPassage(roomRegistry["detention_room"].get(), roomRegistry["dark_crawlspace"].get(), "down", false);
    Passage::createBasicPassage(roomRegistry["dark_crawlspace"].get(), roomRegistry["grue_lair"].get(), "south", true);
}

void GameLoader::initItems() {
    roomRegistry["main_entrance"]->addItem(std::make_shared<Item>(
        "hunter-journal",
        "A worn journal. Scrawled inside: 'Grues fear light... they never ignore meat.'",
        true
    ));

    roomRegistry["main_entrance"]->addItem(std::make_shared<Item>(
        "varsity-jacket",
        "A track jacket belonging to 'ERIC SULLIVAN', caked in a dark residue.",
        true
    ));

    auto frozen_mystery_meat = std::make_shared<Item>(
        "frozen-mystery-meat",
        "A jar of decades-old mystery meat, frozen completely rock-solid.",
        true
    );

    auto freezer = std::make_shared<ContainerItem>("freezer", "An industrial kitchen freezer covered in deep claw marks.");
    freezer->addItem(frozen_mystery_meat);
    roomRegistry["cafeteria"]->addItem(freezer);

    roomRegistry["cafeteria"]->addItem(std::make_shared<Item>("pantry", "A steel storage pantry. A rhythmic tapping sounds from inside."));
    roomRegistry["nurses_office"]->addItem(std::make_shared<Item>("gauze", "A pristine roll of heavy sterile cotton gauze.", true));
    roomRegistry["nurses_office"]->addItem(std::make_shared<Item>("medical-report", "An old clipboard reading: 'The darkness moved.'"));

    auto respirator = std::make_shared<EquippableItem>(
        "respirator-mask",
        "An industrial respirator mask with replaceable filters.",
        StatusEffect::FILTERED_AIR,
        "You secure the respirator over your face and tighten the straps.",
        "You remove the respirator and take a deep breath."
    );
    roomRegistry["nurses_office"]->addItem(respirator);

    auto fuse = std::make_shared<Item>("fuse", "A heavy-duty industrial fuse.", true);
    auto toolbox = std::make_shared<ContainerItem>("toolbox", "A steel toolbox with a rusted latch.");
    toolbox->addItem(fuse);
    roomRegistry["janitors_closet"]->addItem(toolbox);

    roomRegistry["gymnasium"]->addItem(std::make_shared<Item>("rope", "A coiled bundle of heavy utility rope.", true));
    roomRegistry["gymnasium"]->addItem(std::make_shared<Item>("hunter-backpack", "A torn bag containing a note: 'Flashlights fail down there. Use UV.'"));

    auto microwave = std::make_shared<InteractiveDevice>("microwave", "An industrial microwave unit. It currently lacks power.");

    microwave->registerReaction("frozen-mystery-meat", [](GameState& gameState, Player* player) {
        if (!gameState.powerRestored) {
            std::cout << "You put the frozen meat in and press the buttons, but the microwave is dead.\n"
                    << "It needs power to run.\n\n";
            return;
        }

        player->removeItem("frozen-mystery-meat");
        
        std::shared_ptr<Item> thawedMeat = std::make_shared<Item>("thawed-meat", "Vaguely warm, dripping, and highly aromatic bait.", true);
        player->addItem(thawedMeat);
        
        std::cout << "You place the frozen mystery meat inside the microwave and start it.\n"
                << "The platter spins beneath a dim yellow bulb as it hums loudly.\n"
                << "A few minutes later, it dings. You now have thawed meat.\n\n";
    });

    roomRegistry["teachers_lounge"]->addItem(microwave);
    roomRegistry["trophy_room"]->addItem(std::make_shared<Item>("newspaper-clipping", "A clipping from April 1998: 'SEARCH CONTINUES FOR MISSING TRACK TEAM.'"));

    auto trophyCup = std::make_shared<ContainerItem>("silver-trophy", "A dented silver trophy. Something rattles loudly inside.");
    auto keycard = std::make_shared<Item>("keycard", "A faculty keycard stained with dark, dry fluids.", true);
    trophyCup->addItem(keycard);
    roomRegistry["trophy_room"]->addItem(trophyCup);

    roomRegistry["library"]->addItem(std::make_shared<Item>("chemistry-textbook", "A textbook detailing explosive thermite formulations.", true));
    roomRegistry["library"]->addItem(std::make_shared<Item>("yearbook", "The 1998 school yearbook. Several portraits are defaced.", true));

    auto featherCape = std::make_shared<EquippableItem>(
        "feather-cape",
        "A shimmering cloak of iridescent feathers that feels completely weightless.",
        StatusEffect::FLYING,
        "You drape the cape over your shoulders. Gravity loses its grip on you as your feet lift off the floor!",
        "You unfasten the cape. Gravity reasserts itself, bringing you gently back down to solid ground."
    );
    roomRegistry["library"]->addItem(featherCape);

    auto magnesium = std::make_shared<Item>("magnesium", "A glass jar filled with dangerous, highly reactive magnesium powder.", true);
    auto safe = std::make_shared<ContainerItem>("safe", "A digital wall safe concealed behind a collapsed shelf. It requires a code.");
    safe->addItem(magnesium);
    roomRegistry["library"]->addItem(safe);

    roomRegistry["computer_lab"]->addItem(std::make_shared<Item>("floppy-disk", "A vintage 3.5\" disk marked 'Security Record Overrides'.", true));

    auto server = std::make_shared<InteractiveDevice>("server", "An old mainframe terminal rack with an integrated floppy drive.");

    server->registerReaction("floppy-disk", [](GameState& gameState, Player* player) {
        if (!gameState.powerRestored) {
            std::cout << "You try to slide the floppy disk into the server's drive, but the machine is completely dead.\n"
                    << "The rack needs power before it can read any data.\n\n";
            return;
        }

        player->removeItem("floppy-disk");
        gameState.safePasswordKnown = true;
        
        std::cout << "The server rack whirs to life, reading the vintage floppy disk.\n"
                << "Green text flashes across the terminal screen, revealing a security log override code: 7392.\n\n";
    });

    roomRegistry["computer_lab"]->addItem(server);

    auto fusebox = std::make_shared<InteractiveDevice>("fusebox", "The main electrical fuse grid panel.");
    fusebox->registerReaction("fuse", [](GameState& gameState, Player* player) {
        gameState.powerRestored = true;
        player->removeItem("fuse");
        std::cout << "You insert the fuse into the fusebox.\nThe building hums to life.\n\n";
    });
    roomRegistry["boiler_room"]->addItem(fusebox);
    roomRegistry["boiler_room"]->addItem(std::make_shared<Item>("graffiti", "Scribbled words reading: 'IT LIVES BELOW'"));

    roomRegistry["student_records"]->addItem(std::make_shared<Item>("missing-person-files", "Stacks of missing persons folders spanning decades."));
    roomRegistry["student_records"]->addItem(std::make_shared<Item>("principal-note", "A note from Miller: 'Sealing it below didn't save us.'"));
    roomRegistry["student_records"]->addItem(std::make_shared<Item>("evacuation-report", "An April 1998 order: 'Seal all underground access points.'"));
    roomRegistry["student_records"]->addItem(std::make_shared<Item>("maintenance-map", "A blueprint showing a functional hidden route out of Detention."));

    roomRegistry["science_lab"]->addItem(std::make_shared<Item>("chalkboard", "Dusty instructions: 'LIGHT + HEAT + BAIT. SYNTHESIZE AT BENCH.'"));
    roomRegistry["science_lab"]->addItem(std::make_shared<Item>("burned-notes", "Scraps of parchment reading: 'The creature always comes for meat.'"));

    auto synthesisBench = std::make_shared<InteractiveDevice>("synthesis-bench", "A chemistry station containing mixing tracks.");

    auto checkSynthesisFormula = [](GameState& gameState, Player* player) {
        if (gameState.magnesiumReady && gameState.solventReady && gameState.meatReady) {
            std::cout << "======================================================================\n"
                    << "With all three necessary components laid out, you execute the formula!\n"
                    << "You slowly suspend the reactive magnesium powder within the volatile solvent...\n"
                    << "==> YOU HAVE CRAFTED: thermite-bait\n"
                    << "======================================================================\n\n";

            player->removeItem("magnesium");
            player->removeItem("solvent");
            player->removeItem("thawed-meat");

            std::shared_ptr<Item> thermiteBait = std::make_shared<Item>("thermite-bait", "A volatile chemical payload wrapped in pungent meat.", true);
            player->addItem(thermiteBait);
            gameState.trapCrafted = true;
        } else {
            std::cout << "The bench looks incomplete. You still need to add more components from the checklist.\n\n";
        }
    };

    synthesisBench->registerReaction("magnesium", [&checkSynthesisFormula](GameState& gameState, Player* player) {
        if (gameState.magnesiumReady) {
            std::cout << "You've already prepared the magnesium powder on the bench.\n";
            return;
        }
        gameState.magnesiumReady = true;
        std::cout << "You measure out the fine gray magnesium powder and arrange it on the bench.\n";
        checkSynthesisFormula(gameState, player);
    });

    synthesisBench->registerReaction("solvent", [&checkSynthesisFormula](GameState& gameState, Player* player) {
        if (gameState.solventReady) {
            std::cout << "The volatile solvent container is already prepared on the bench.\n";
            return;
        }
        gameState.solventReady = true;
        std::cout << "You carefully set down the volatile industrial solvent on the workstation.\n";
        checkSynthesisFormula(gameState, player);
    });

    synthesisBench->registerReaction("thawed-meat", [&checkSynthesisFormula](GameState& gameState, Player* player) {
        if (gameState.meatReady) {
            std::cout << "The thawed meat portion is already prepared on the mixing tray.\n";
            return;
        }
        gameState.meatReady = true;
        std::cout << "You lay the dripping, highly aromatic thawed mystery meat onto the central glass tray.\n";
        checkSynthesisFormula(gameState, player);
    });

    roomRegistry["science_lab"]->addItem(synthesisBench);

    auto chemicalCage = std::make_shared<ContainerItem>("chemical-cage", "An electronic containment locker wrapped in wire mesh.");
    auto solvent = std::make_shared<Item>("solvent", "A volatile bottle of industrial chemical stabilizing solvent.", true);
    solvent->setTakeGuard([](Player* player) {
        if (!player->hasStatusEffect(StatusEffect::FILTERED_AIR)) {
            std::cout
                << "The bottle sits behind a cloud of toxic chemical fumes.\n"
                << "Your eyes immediately begin watering and your lungs burn.\n"
                << "You'll need respiratory protection before entering the vapor.\n\n";

            return false;
        }
        return true;
    });

    chemicalCage->addItem(solvent);
    roomRegistry["chem_storage"]->addItem(chemicalCage);

    auto lighter = std::make_shared<EquippableItem>(
        "lighter", 
        "A vintage metal Zippo lighter. Filled and functional.",
        StatusEffect::ILLUMINATING,
         "You flick open the Zippo and strike the wheel. A steady flame springs to life, casting warm light through the darkness.",
        "You slide the cool metal casing of the lighter back out of your pocket."
    );

    lighter->setTakeGuard([](Player* player) {
        if (!player->hasStatusEffect(StatusEffect::FLYING)) {
            std::cout << "The vintage lighter is resting on the oak desk hovering near the ceiling skylight.\n"
                    << "You jump from the floor, but it's completely out of physical reach. You need to fly up.\n\n";
            return false;
        }
        return true;
    });

    roomRegistry["principals_office"]->addItem(lighter);
    roomRegistry["principals_office"]->addItem(std::make_shared<Item>("tape-recorder", "A tape deck holding a final warning message: 'Run.'"));

    roomRegistry["detention_room"]->addItem(std::make_shared<Item>("graffiti", "Desks carved with chilling names: 'ERIC WAS HERE', 'DON'T GO BELOW'."));
    roomRegistry["detention_room"]->addItem(std::make_shared<Item>("utility-chute", "An open utility chute plunging straight down into the shadows."));

    auto grue = std::make_shared<InteractiveDevice>("grue", "A shifting, terrifying mass of pure shadow lurking in the corners.");

    grue->registerReaction("thawed-meat", [](GameState& gameState, Player* player) {
        std::cout << "You toss the raw thawed meat toward the shadows. The Grue snaps it up instantly,\n"
                << "swallowing it in one bite. It licks its jaws and turns back to you, still hungry.\n"
                << "It didn't do anything to stop it. You need something more dangerous than just food.\n\n";
    });

    grue->registerReaction("thermite-bait", [](GameState& gameState, Player* player) {
        std::cout << "Keeping your light source raised high with one hand, you use your free hand\n"
                << "to hurl the heavy, foul-smelling thermite-bait directly at the mass of shadows.\n\n"
                << "The Grue freezes. Its multi-faceted eyes track the scent of the meat through the air.\n"
                << "With a horrific tearing sound, it lunges forward and begins greedily snapping\n"
                << "its jaws around the chemical-soaked payload, completely distracted!\n\n"
                << "==> The Grue is distracted! The bait is exposed! You need to IGNITE it!\n\n";

        gameState.grueBaited = true;
        player->removeItem("thermite-bait");
    });

    grue->registerReaction("lighter", [](GameState& gameState, Player* player) {
        if (!gameState.grueBaited) {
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

        gameState.gameOver = true; 
    });
    roomRegistry["grue_lair"]->addItem(grue);
}

void GameLoader::initNPCs() {
    auto vance = std::make_shared<NPC>("vance", "Vance 'The Torch'", "silhouette", CharacterState::Hidden);
    vance->addDialogueTopic("coverup", "Miller locked the exits from the outside in '98. He knew what was scratching inside those boiler tubes.");
    vance->addDialogueTopic("trap", "The formula requires an intense chemical heat catalyst. Without it, the trap won't pop.");
    vance->addDialogueTopic("grue", "It doesn't stalk you like an animal. It moves *with* the shadows. If your light dies, you are already dead.");
    vance->addDialogueTopic("greeting", "Drop that light! Drop it or we both go up in smoke! Who sent you down here? Was it Miller?!");
    roomRegistry["science_lab"]->setNPC(vance);

    auto eric = std::make_shared<NPC>("eric", "The Spectre of Eric Sullivan", "bleachers", CharacterState::Hidden);
    eric->addDialogueTopic("coverup", "We were running late night track practice. Principal Miller locked the double doors from the hallway. We screamed... but he just walked away.");
    eric->addDialogueTopic("track_team", "There were five of us. We thought we could outrun anything. But you can't outrun something that doesn't have a body.");
    eric->addDialogueTopic("trap", "A hunter tried this years ago. Left notes on the chalkboard. He forgot one thing: you have to blind it *before* you spring the trap.");
    eric->addDialogueTopic("greeting", "Are you alive? Or are you another trick born from the dark floorboards?");
    roomRegistry["gymnasium"]->setNPC(eric);

    auto brenda = std::make_shared<NPC>("brenda", "Brenda Vance", "pantry", CharacterState::Hidden);
    brenda->addDialogueTopic("tunnels", "The maps are wrong. The old maintenance shafts didn't cave in accidentally. Miller dynamited them to lock it down.");
    brenda->addDialogueTopic("grue", "I saw it pass the window. It doesn't have a solid form... it's like liquid absolute darkness shifting over the tiles.");
    brenda->addDialogueTopic("greeting", "Stay back! Get away from the door! It's right behind you, I know it is!");
    roomRegistry["cafeteria"]->setNPC(brenda);
}

void GameLoader::initDoors(std::shared_ptr<GameState> gameState) {
    std::shared_ptr<Item> keycard = std::make_shared<Item>("keycard", "A faculty keycard stained with dark, dry fluids.", true);

    Door::createDoor(roomRegistry["gymnasium"].get(), roomRegistry["teachers_lounge"].get(), "east", "Reinforced electronic staff door", "A reinforced electronic staff door.", keycard, gameState);
    Door::createDoor(roomRegistry["science_lab"].get(), roomRegistry["chem_storage"].get(), "west", "Reinforced chemical cage door", "A reinforced chemical cage door with electronic locking mechanisms.", keycard, gameState);
    Door::createDoor(roomRegistry["science_lab"].get(), roomRegistry["principals_office"].get(), "east", "Security door", "An imposing security door with claw marks across its surface.", keycard, gameState);
}