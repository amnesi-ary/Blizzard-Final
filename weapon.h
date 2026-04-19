#ifndef WEAPON_H
#define WEAPON_H

#include <string>

enum WeaponType { sword, bomb, arrow, empty };

class Weapon {
public:
    WeaponType type_; // sword, bomb, arrow 编号分别为 0, 1, 2
    int damage_;
    int durability_;

    static int s_arrow_damage;

    int use();
    int damage_by_strength_enemy(int strength);
    int damage_by_strength_self(int strength);

    Weapon(WeaponType type);
    Weapon(WeaponType type, int damage);

    bool operator< (Weapon& other);

    static std::string name(WeaponType type);
};

#endif