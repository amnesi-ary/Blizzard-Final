#ifndef WARRIOR_H
#define WARRIOR_H

#include <vector>
#include <string>
#include <utility>
#include "weapon.h"
#include "home.h"

enum WarriorType { dragon, ninja, iceman, lion, wolf };

extern std::map<WarriorType, int> init_health; // in main.cpp

class Warrior {
public:
    WarriorType type_;
    int         idx_;
    int         health_;
    int         strength_;
    Home*       home_;

    bool        died();

    // weapon
    std::vector<Weapon> weapons_; // 0, 1, 2

    // attack
    int                 current_weapon_;
    void                attack_init();
    int                 damage();
    std::pair<int, int> attack();
    int                 shot();
    bool                has_attack_ability();
    void                check_weapon();

    // while moving forward, execute this
    void move();

    // dragon kit
    double dragon_morale_;
    void dragon_morale_change(bool is_winner);

    // lion kit
    static int lion_loyalty_decay_;
    int lion_loyalty_;

    // iceman kit
    int iceman_steps_;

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