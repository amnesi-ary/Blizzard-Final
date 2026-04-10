#ifndef WEAPON_H
#define WEAPON_H

#include <string>

enum WeaponType { sword, bomb, arrow };

class Weapon {
public:
    WeaponType type_; // sword, bomb,和arrow, 编号分别为0, 1, 2
    int durability_;

    int use();
    int damage_enemy(int strength);
    int damage_self(int strength);

    Weapon(WeaponType type);

    bool operator< (Weapon& other);

    static std::string name(WeaponType type);
};

#endif