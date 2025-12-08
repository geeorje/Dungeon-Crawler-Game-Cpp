#include "Player.h"
#include <iostream>
#include <algorithm>
#include <cctype>

// TODO: Implement Player constructor
// HINTS:
// - MUST call Character base constructor. 
//
Player::Player(const std::string& name)
    : Character(name, 100, 10, 5),
      level(1), experience(0), gold(0),
      equipped_weapon(NULL), equipped_armor(NULL) {
}


// TODO: Implement Player destructor
// HINTS:
// - CRITICAL: Must delete all items in inventory to prevent memory leaks!
// - DON'T delete equipped_weapon or equipped_armor - they point to items
//   already in the inventory, so they're already deleted!
//
Player::~Player() {
    // TODO: Delete all inventory items
    for(size_t i = 0; i < inventory.size(); i++){
        delete inventory[i];
    }
    inventory.clear();
}



// TODO: Override displayStats
// HINTS:
// - Show player-specific information
// - Include: level, HP, attack (with weapon bonus), defense (with armor bonus), gold, experience
// - Show equipped weapon and armor names if any
// - Use decorative formatting (borders, headers)
// - Use getters to access inherited Character data
//
void Player::displayStats() const {
    // TODO: Display comprehensive player stats
    
    int attackBonus = 0;
    int defenseBonus = 0;
    if(equipped_weapon && equipped_weapon->getType() == "Weapon"){
        attackBonus = equipped_weapon->getValue();
    }
    if(equipped_armor && equipped_armor->getType() == "Armor"){
        defenseBonus = equipped_armor->getValue();
    }

    std::cout << "----- " << getName() << "'s STATS -----" << std::endl;
    std::cout << "   Level: " << level << std::endl;
    std::cout << "   HP: " << getCurrentHP() << "/" << getMaxHP() << std::endl;
    std::cout << "   Attack: " << getAttack() << " (+" << attackBonus << ")" << std::endl;
    std::cout << "   Defense: " << getDefense() << " (+" << defenseBonus << ")" << std::endl;
    std::cout << "   Gold: " << gold << std::endl;
    std::cout << "   XP: " << experience << "/" << level*100 << std::endl; 
}


// TODO: Override calculateDamage to include weapon bonus
// HINTS:
// - If weapon is equipped, add weapon's damage bonus
// - Return total damage
//
int Player::calculateDamage() const {
    // TODO: Calculate damage with weapon bonus
   
    int dmg = Character::calculateDamage();
    if(equipped_weapon && equipped_weapon->getType() == "Weapon"){
        dmg += equipped_weapon->getValue();
    }
    return dmg;
}


// TODO: Implement addItem
// HINTS:
// - Add item to inventory vector using push_back()
// - Print pickup message with item name
//
void Player::addItem(Item* item) {
    // TODO: Add item to inventory
    inventory.push_back(item);
    std::cout << "Picked up: " << item->getName() << "!" << std::endl;
}



// TODO: Implement removeItem
// HINTS:
// - Search inventory for item by name (case-insensitive comparison)
// - If found: delete the item, then erase from vector
// - If not found: print error message
// - Remember: inventory.erase(inventory.begin() + i) to remove at index i
//
void Player::removeItem(const std::string& item_name) {
    // TODO: Find and remove item from inventory
    std::string lower = item_name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    for(std::vector<Item*>::iterator i = inventory.begin(); i != inventory.end(); i++){
        Item* item = *i;
        std::string cur = item->getName();
        std::transform(cur.begin(), cur.end(), cur.begin(), ::tolower);

        if(cur == lower){
            if(item == equipped_weapon){
                equipped_weapon = NULL;
            }
            if(item == equipped_armor){
                equipped_armor = NULL;
            }
            delete item;
            inventory.erase(i);
            return;
        }

    }
    std::cout << "Item not found: " << item_name << std::endl;
}

// TODO: Implement displayInventory
// HINTS:
// - Print header: "----- Inventory -----"
// - If inventory is empty, print "Empty"
// - Otherwise, loop through and print each item's name and type
// - Format: "- ItemName (ItemType)"
// - Print footer: "--------------------"
//
void Player::displayInventory() const {
    // TODO: Display all items in inventory
    std::cout << "----- Inventory -----" << std::endl;
    if (inventory.empty()) {
     std::cout << "Empty" << std::endl;
    } else {
        for (std::vector<Item*>::const_iterator i = inventory.begin(); i != inventory.end(); ++i) {
            const Item* item = *i;
            if (item) {
                std::cout << "- " << item->getName() << " (" << item->getType() << ")" << std::endl;
            }
        }
    }
    std::cout << "---------------------" << std::endl;
}   


// TODO: Implement hasItem
// HINTS:
// - Search inventory for item by name (case-insensitive)
// - Return true if found, false otherwise
// - Use same case-insensitive comparison as removeItem
//
bool Player::hasItem(const std::string& item_name) const {
    // TODO: Check if item exists in inventory
    std::string lower = item_name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    for (std::vector<Item*>::const_iterator i = inventory.begin(); i != inventory.end(); ++i) {
        const Item* item = *i;
        if (!item) {
            continue;
        }
        std::string cur = item->getName();
        std::transform(cur.begin(), cur.end(), cur.begin(), ::tolower);
        if (cur == lower) {
            return true;
        }

    }
    return false;
}


// TODO: Implement getItem
// HINTS:
// - Search inventory for item by name (case-insensitive)
// - Return pointer to item if found
// - Return NULL if not found
//
Item* Player::getItem(const std::string& item_name) {
   
    std::string lower = item_name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    for (std::vector<Item*>::iterator i = inventory.begin(); i != inventory.end(); ++i) {
        Item* item = *i;
        if(!item){
            continue;
        }
        std::string cur = item->getName();
        std::transform(cur.begin(), cur.end(), cur.begin(), ::tolower);
        if(cur == lower){
            return item;
        }
    }
    return NULL;
}


// TODO: Implement equipWeapon
// HINTS:
// - Get item from inventory using getItem()
// - Check if item exists (not NULL)
// - Check if item type is "Weapon"
// - If current weapon equipped, print unequip message
// - Set equipped_weapon pointer to this item
// - Print equip message
//
void Player::equipWeapon(const std::string& weapon_name) {
    // TODO: Equip weapon from inventory
    Item* item = getItem(weapon_name);
    if(!item){
        std::cout << "Unable to equip: " << weapon_name << std::endl;
        return;
    }
    if (item->getType() != "Weapon"){
        std::cout << "Item is not a weapon." << std::endl;
        return;
    }
    if(equipped_weapon){
        std::cout << "Unequipped: " << equipped_weapon->getName() << std::endl;
    }
    equipped_weapon = item;
    std::cout << "Equipped weapon: " << item->getName() << std::endl;

}


// TODO: Implement equipArmor
// HINTS:
// - Similar to equipWeapon but for armor
// - Check if item type is "Armor"
// - Set equipped_armor pointer
//
void Player::equipArmor(const std::string& armor_name) {
    // TODO: Equip armor from inventory
    Item* armor = getItem(armor_name);
    if(!armor){
        std::cout << "Unable to equip: " << armor_name << std::endl;
        return;
    }
    if(armor->getType() != "Armor"){
        std::cout << "Item is not armor." << std::endl;
        return;
    }
    if(equipped_armor){
        std::cout << "Unequipped: " << equipped_armor->getName() << std::endl;
    }
    equipped_armor = armor;
    std::cout << "Equipped armor: " << armor->getName() << std::endl;
}


// TODO: Implement unequipWeapon
// HINTS:
// - Check if weapon is currently equipped
// - If so, print message and set equipped_weapon to NULL
// - If not, print error message
//
void Player::unequipWeapon() {
    // TODO: Unequip current weapon
    if(equipped_weapon){
        std::cout << "Unequipped: " << equipped_weapon->getName() << std::endl;
        equipped_weapon = NULL;
        return;
    }
    std::cout << "No weapon is currently equipped." << std::endl;
    
}


// TODO: Implement unequipArmor
// HINTS:
// - Similar to unequipWeapon
// - Set equipped_armor to NULL
//
void Player::unequipArmor() {
    // TODO: Unequip current armor
    if(equipped_armor){
        std::cout << "Unequipped: " << equipped_armor->getName() << std::endl;
        equipped_armor = NULL;
        return;
    }
    std::cout << "No Armor is currently equipped." << std::endl;

}


// TODO: Implement useItem
// HINTS:
// - Get item from inventory using getItem()
// - Check if item exists (not NULL)
// - Check if item type is "Consumable"
// - Cast to Consumable*: Consumable* consumable = static_cast<Consumable*>(item)
// - Check if already used: consumable->isUsed()
// - Get healing amount: consumable->getHealingAmount()
// - Call heal() with that amount
// - Call consumable->use() to mark as used
// - Remove item from inventory (it's been consumed!)
//
void Player::useItem(const std::string& item_name) {
    // TODO: Use consumable item
    Item* item = getItem(item_name);
    if(!item){
        std::cout << "Item does not exist." << std::endl;
        return;
    }
    if(item->getType() != "Consumable"){
        std::cout << "Cannot consume: " << item_name << "." << std::endl;
        return;
    }
    Consumable* consumable = static_cast<Consumable*>(item);
    if(consumable->isUsed()){
        std::cout << item_name << " has already been used." << std::endl;
        return;
    }
    int healingAmount = consumable->getHealingAmount();
    consumable->use();
    heal(healingAmount);
    removeItem(item_name);
}


// TODO: Implement gainExperience
// HINTS:
// - Add experience points
// - Print message showing exp gained
// - Check if enough exp to level up: if (experience >= level * 100)
// - If so, call levelUp()
//
void Player::gainExperience(int exp) {
    // TODO: Add experience and check for level up
    experience += exp;
    std::cout << "Experience Gained: " << exp << std::endl;
    if(experience >= level * 100) {
        levelUp();
    }
}


// TODO: Implement levelUp
// HINTS:
// - Increment level
// - Reset experience to 0
// - Increase stats:
//   * Increase max_hp by 10 (use setMaxHP())
//   * Set current_hp to max (full heal on level up)
//   * Increase attack by 2
//   * Increase defense by 1
// - Print celebratory level up message
// - Display new stats
//
void Player::levelUp() {
    // TODO: Level up the player
    std::cout << "Congratulations! You leveled up!" << std::endl;
    std::cout << level << " >>>>>>>> " << level+1 << "!" << std::endl;
    level++;
    experience = 0;
    setMaxHP(10 + getMaxHP());
    setCurrentHP(getMaxHP());
    setAttack(2 + getAttack());
    setDefense(1 + getDefense());
    displayStats();


}
