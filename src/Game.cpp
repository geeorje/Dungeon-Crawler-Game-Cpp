#include "Game.h"
#include <iostream>
#include <sstream>
#include <algorithm>

// TODO: Implement Game constructor
Game::Game() : player(NULL), current_room(NULL), 
               game_over(false), victory(false) {
}


// TODO: Implement Game destructor
Game::~Game() {
    // TODO: Clean up player and all rooms
    if(player){
        delete player;
        player = NULL;
    }
    for(std::map<std::string, Room*>::iterator i = world.begin(); i != world.end(); i++){
        delete i->second;
    }
    world.clear();
}


// TODO: Implement initializeWorld
// HINTS:
// - Create all rooms with new
// - Add each room to world using addRoom()
// - Connect rooms using connectRooms()
// - Add monsters to appropriate rooms using room->setMonster()
// - Add items to rooms using room->addItem()
// - Set current_room to starting room (entrance)
//
// SUGGESTED WORLD LAYOUT:
//                [Throne Room]
//                     |
//     [Armory] - [Hallway] - [Treasury]
//                     |
//                 [Entrance]
//
// MONSTERS:
// - Hallway: Goblin
// - Armory: Skeleton
// - Treasury: Skeleton
// - Throne Room: Dragon (boss!)
//
// ITEMS:
// - Entrance: Small Potion
// - Armory: Iron Sword, Chain Mail
// - Treasury: Health Potion
//
void Game::initializeWorld() {  // ROOMS TO CREATE : entrance, hallway, armory, treasury, throne room
    // TODO: Create rooms
    Room* entrance = new Room("Dungeon Entrance", "A dark stone corridor...");
    Room* hallway = new Room("Dungeon Hallway", "A mysterious hallway filled with cobwebs...");
    Room* armory = new Room("Dungeon Armory", "A large room filled with weapons");
    Room* treasury = new Room("Dragon King's Treasury", "The treasure room of the Dragon King");
    Room* throneRoom = new Room("Dragon King's Throne Room", "The large throne room of the legendary Dragon King");
    
    // TODO: Add rooms to world
    addRoom(entrance); addRoom(hallway); addRoom(armory); addRoom(treasury); addRoom(throneRoom);
    
    // TODO: Connect rooms bidirectionally
    connectRooms("Dungeon Entrance", "north", "Dungeon Hallway");
    connectRooms("Dungeon Hallway", "west", "Dungeon Armory");
    connectRooms("Dungeon Hallway", "east", "Dragon King's Treasury");
    connectRooms("Dungeon Hallway", "north", "Dragon King's Throne Room");
    // TODO: Add monsters
    hallway->setMonster(new Goblin());
    armory->setMonster(new Skeleton());
    treasury->setMonster(new Skeleton());
    throneRoom->setMonster(new Dragon());
    // TODO: Add items
    entrance->addItem(new Consumable("Small Potion", "Restores 10 HP", 10));
    armory->addItem(new Weapon("Iron Sword", "A sturdy blade", 25));
    armory->addItem(new Armor("Chain Mail", "Protective Armor", 30));
    treasury->addItem(new Consumable("Health Potion", "Restores 30 HP", 30));
    // TODO: Set starting room
    current_room = entrance;
}


// TODO: Implement createStartingInventory
// HINTS:
// - Give player starting weapon: Rusty Dagger (damage +2)
// - Give player starting food: Bread (heals 5 HP)
// - Use: player->addItem(new Weapon(...))
//
void Game::createStartingInventory() {
    // TODO: Give player starting items
    player->addItem(new Weapon("Rusty Dagger", "A dull, rusting blade", 10));
    player->addItem(new Consumable("Bread", "A small loaf that restores a bit of health", 8));
}


// TODO: Implement addRoom
// HINTS:
// - Check if room pointer is not NULL
// - Add to world map using room's name as key
// - Use: world[room->getName()] = room
//
void Game::addRoom(Room* room) {
    // TODO: Add room to world map
    if(!room) return;
    world[room->getName()] = room;
}


// TODO: Implement connectRooms
// HINTS:
// - Look up both rooms in world map
// - If both exist:
//   - Add forward direction: room1->addExit(direction, room2)
//   - Determine reverse direction:
//     * north ↔ south
//     * east ↔ west
//   - Add reverse direction: room2->addExit(reverse, room1)
//
void Game::connectRooms(const std::string& room1_name, const std::string& direction,
                       const std::string& room2_name) {
    // TODO: Connect rooms bidirectionally
    std::map<std::string, Room*>::iterator i1 = world.find(room1_name);
    std::map<std::string, Room*>::iterator i2 = world.find(room2_name);
    if(i1 == world.end() || i2 == world.end()){
        return;
    }
    Room* room1 = i1->second;
    Room* room2 = i2->second;

    room1->addExit(direction,room2);

    std::string reverse;
    if(direction == "north"){
        reverse = "south";
    } else if (direction == "south"){
        reverse = "north";
    } else if (direction == "west"){
        reverse = "east";
    } else if (direction == "east"){
        reverse = "west";
    }

    if(!reverse.empty()){
        room2->addExit(reverse,room1);
    }
}


// TODO: Implement run - main game loop
// HINTS:
// - Print welcome message and game title
// - Get player name from input 
// - Create player: player
// - Call initializeWorld()
// - Call createStartingInventory()
// - Display starting room
// - Mark starting room as visited
// - Main loop: 
//   - Print prompt: "> "
//   - Get command (use std::getline)
//   - Convert to lowercase (use std::transform)
//   - Call processCommand()
//   - Check victory condition
//   - Check defeat condition (player dead)
//
void Game::run() {
    // TODO: Implement main game loop
    std::cout << "-----  Dungeon Crawler RPG  -----" << std::endl;
    std::cout << "Enter your name: ";
    std::string name;
    std::getline(std::cin, name);
    if(name.empty()){
        name = "Hero";
    }

    player = new Player(name);
    initializeWorld();
    createStartingInventory();

    current_room->display();
    current_room->markVisited();

    while(!game_over){
        std::cout << "> ";
        std::string command;
        if(!std::getline(std::cin, command)){
            break;
        }
        std::transform(command.begin(), command.end(), command.begin(), ::tolower);
        processCommand(command);

        if(!victory && current_room && !player->isAlive()){
            game_over = true;
        }
        if(victory){
            game_over = true;
        }
    }
    if(victory){
        std::cout << "Victory! Tremendous job, Hero." << std::endl;
    } else if (!player->isAlive()){
        std::cout << "The dungeon claims another victim." << std::endl;
    } else{
        std::cout << "Game Over." << std::endl;
    }
}


// TODO: Implement processCommand
// HINTS:
// - Parse command into verb and object
// - Extract first word as verb
// - Rest of line is object
// - Dispatch to appropriate method based on verb:
//   * "go" or "move" → move(object)
//   * "look" or "l" → look()
//   * "attack" or "fight" → attack()
//   * "pickup" or "get" or "take" → pickupItem(object)
//   * "inventory" or "i" → inventory()
//   * "use" → useItem(object)
//   * "equip" or "e" → equip(object)
//   * "stats" → player->displayStats()
//   * "help" or "h" or "?" → help()
//   * "quit" or "exit" → set game_over to true
//
void Game::processCommand(const std::string& command) {
    // TODO: Parse and dispatch command
    std::istringstream iss(command);
    
    std::string verb;
    iss >> verb;
    std::string object;
    std::getline(iss,object);
    if(!object.empty() && object[0] == ' ') {
        object.erase(0,1); // erase the space before the object after verb
    }
    if(verb == "go" || verb == "move"){
        move(object);
    } else if (verb == "look" || verb == "l"){
        look();
    } else if (verb == "attack" || verb == "fight"){
        attack();
    } else if (verb == "inventory" || verb == "i"){
        inventory();
    } else if (verb == "pickup" || verb == "get" || verb == "take"){
        pickupItem(object);
    } else if (verb == "use"){
        useItem(object);
    } else if (verb == "equip" || verb == "e"){
        equip(object);
    } else if (verb == "stats"){
        player->displayStats();
    } else if (verb == "help" || verb == "h" || verb == "?"){
        help();
    } else if (verb == "quit" || verb == "q"){
        game_over = true;
    } else {
        std::cout << "Unkown command, Try again. Type help or h for a list of commands. " << std::endl;
    }
}


// TODO: Implement move
// HINTS:
// - Check if monster blocks path (current_room->hasMonster())
// - If blocked, print message and return
// - Get exit in specified direction
// - If exit exists:
//   - Update current_room
//   - Display new room
//   - Mark as visited
// - Otherwise print error: "You can't go that way!"
//
void Game::move(const std::string& direction) {
    // TODO: Move to adjacent room
    if(current_room->hasMonster()){
        std::cout << "A " << current_room->getMonster()->getName() << " blocks your path!" << std::endl;
        return;
    }
    
    Room* next_room = current_room->getExit(direction);
    if(next_room){
        current_room = next_room;
        current_room->display();
        current_room->markVisited();
    }else{
        std::cout << "You can't go that way!" << std::endl;
    }
}


// TODO: Implement look
// HINTS:
// - Simply display current room
//
void Game::look() {
    // TODO: Display current room
    current_room->display();
}


// TODO: Implement attack
// HINTS:
// - Check if monster in room
// - If no monster, print message and return
// - If monster present, call combat()
//
void Game::attack() {
    if(!current_room->hasMonster()){
        std::cout << "No monsters to be found here..." << std::endl;
        return;
    }
    else{
        combat(current_room->getMonster());
    }
}

// TODO: Implement combat
// HINTS:
// - Print "=== COMBAT BEGINS ==="
// - Combat loop: while both player and monster are alive
//   - Prompt for player action: attack/use <item>/flee
//   - If attack:
//     * Calculate player damage
//     * Monster takes damage
//     * If monster dead:
//       - Print victory
//       - Player gains exp and gold
//       - Get loot from monster
//       - Add loot to current room
//       - Check if Dragon 
//       - Clear monster from room
//       - Break from loop
//   - If use:
//     * Extract item name from command
//     * Call player->useItem()
//   - If flee:
//     * Print message and break
//   - Monster turn (if alive):
//     * Print attack message
//     * Calculate monster damage 
//     * Player takes damage
// - Print "=== COMBAT ENDS ==="
//
void Game::combat(Monster* monster) {
    // TODO: Implement turn-based combat
    std::cout << "=== COMBAT BEGINS ===" << std::endl;
    while(player->isAlive() && monster->isAlive()){
        player->displayStatus();
        std::cout << " vs. ";
        monster->displayStatus();   
        std::cout << "" << std::endl;
    
        std::cout << "(attack/use <item>/flee): ";
        std::string decision;
        if(!std::getline(std::cin, decision)){
            break;
        }
        std::transform(decision.begin(), decision.end(), decision.begin(), ::tolower);
        
        if(decision == "attack" || decision == "a"){
            int damage = player->calculateDamage();
            monster->takeDamage(damage);
            if(!monster->isAlive()){
                std::cout << "You defeated the " << monster->getName() << "!" << std::endl;
                player->gainExperience(monster->getExperienceReward());
                player->addGold(monster->getGoldReward());
                std::vector<Item*> loot = monster->dropLoot();
                for(size_t i = 0; i < loot.size(); i++){
                    current_room->addItem(loot[i]);
                }
                if(monster->getName() == "Dragon"){
                    victory = true;
                }
                current_room->clearMonster();
                break;
            }                                                             /* This if .substr in the if statement was */
        } else if(decision.size() >= 3 && decision.substr(0,3) == "use"){ /* generated by AI as I asked how to check if the */ 
            std::istringstream iss(decision);                             /* verb was use without doing isstringstream beforehand*/
            std::string verb;
            iss >> verb;
            std::string itemName;
            std::getline(iss, itemName);
            if(!itemName.empty() && itemName[0] == ' '){
                itemName.erase(0,1);
            }
            if(!itemName.empty()){
                player->useItem(itemName);
            } else{
                std::cout << "Incorrect Item Name? Try again." << std::endl;
                continue;
            }
        } else if(decision == "flee"){
            std::cout << "You flee from combat!" << std::endl;
            break;
        } else {
            std::cout << "Unknown Action. Try again." << std::endl;
            continue; // Don't advance the monster turn on invalid input
        }

        if(monster->isAlive()){
            std::cout << monster->getAttackMessage() << std::endl;
            int monsterDamage = monster->calculateDamage();
            player->takeDamage(monsterDamage);
        }
    }
    std::cout << "=== COMBAT ENDS ===" << std::endl;
}


// TODO: Implement pickupItem
// HINTS:
// - Get item from current room
// - If exists:
//   - Add to player inventory
//   - Remove from room (ownership transfer!)
// - Otherwise print error
//
void Game::pickupItem(const std::string& item_name) {
    // TODO: Pick up item from room
    Item* cur = current_room->getItem(item_name);
    if(!cur){
        std::cout << "No such item exists. " << std::endl;
        return;
    }
    player->addItem(cur);
    current_room->removeItem(item_name);
}


// TODO: Implement inventory
//
void Game::inventory() {
    // TODO: Display player inventory
    player->displayInventory();
}


// TODO: Implement useItem
// HINTS:
// - Call player->useItem(item_name)
//
void Game::useItem(const std::string& item_name) {
    // TODO: Use item from inventory
    player->useItem(item_name);
}


// TODO: Implement equip
// HINTS:
// - Get item from player inventory
// - Check if item exists
// - Check item type:i
//   - If "Weapon": call player->equipWeapon()
//   - If "Armor": call player->equipArmor()
//   - Otherwise: print error (can't equip consumables)
//
void Game::equip(const std::string& item_name) {
    // TODO: Equip weapon or armor
    Item* item = player->getItem(item_name);
    if(!item){
        std::cout << "This item doesn't exist." << std::endl;
        return;
    }
    std::string type = item->getType();
    if(type == "Weapon"){
        player->equipWeapon(item_name);
    } else if (type == "Armor"){
        player->equipArmor(item_name);
    } else{
        std::cout << "Can't equip Consumables." << std::endl;
    }
}


// TODO: Implement help
// HINTS:
// - Print all available commands with descriptions
// - Format nicely with headers
// - Commands:
//   * go <direction> - Move
//   * look - Look around
//   * attack - Attack monster
//   * pickup <item> - Pick up item
//   * inventory - Show inventory
//   * use <item> - Use consumable
//   * equip <item> - Equip weapon/armor
//   * stats - Show character stats
//   * help - Show this help
//   * quit - Exit game
//
void Game::help() {
    // TODO: Display help message
    std::cout << "Commands:" << std::endl;
    std::cout << "  go <direction>   - Move north/south/east/west" << std::endl;
    std::cout << "  look             - Look around the room" << std::endl;
    std::cout << "  attack           - Attack the monster in the room" << std::endl;
    std::cout << "  pickup <item>    - Pick up an item" << std::endl;
    std::cout << "  inventory        - Show your inventory" << std::endl;
    std::cout << "  use <item>       - Use a consumable item" << std::endl;
    std::cout << "  equip <item>     - Equip a weapon or armor" << std::endl;
    std::cout << "  stats            - Show your stats" << std::endl;
    std::cout << "  help             - Show help message" << std::endl;
    std::cout << "  quit             - Exit the game" << std::endl;
}
