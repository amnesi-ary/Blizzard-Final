#ifndef WARRIOR_H
#define WARRIOR_H

#include <vector>
#include <string>
#include <utility>
#include "weapon.h"
#include "home.h"

enum WarriorType { dragon, ninja, iceman, lion, wolf };

class Warrior {
public:
    WarriorType type_;
    int         idx_;
    int         health_;
    int         strength_;
    Home*       home_;

    std::vector<Weapon> weapons_;

    // attack
    int                 current_weapon_;
    void                attack_init();
    std::pair<int, int> attack();
    bool                has_attack_ability();
    void                check_weapon();

    // while moving forward, execute this
    void move();

    // lion kit
    static int lion_loyalty_decay_;
    int lion_loyalty_;

    Warrior(
        WarriorType type,
        Home* party,
        int idx,
        int health,
        int strength
    );

    std::string name();
    std::string report();
};

#endif