#include "weapon.h"

int Weapon::s_arrow_damage = 0;

int Weapon::use()
{
    int d;
    switch (type_) {
    case sword:
        d = damage_;
        damage_ = damage_ * 8 / 10;
        break;
    case arrow:
        d = s_arrow_damage;
    case bomb:
        durability_ --;
    }
    return d;
}

int Weapon::damage_by_strength_enemy(int strength)
{
    switch (type_)
    {
    case sword:
        return strength * 2 / 10;
    case bomb:
        return strength * 4 / 10;
    case arrow:
        return strength * 3 / 10;
    default:
        break;
    }
    return 0;
}

int Weapon::damage_by_strength_self(int strength)
{
    switch (this->type_)
    {
    case bomb:
        return (int)(strength * 4 / 10) / 2;
    default:
        break;
    }
    return 0;
}

Weapon::Weapon(WeaponType type)
{
    this->type_ = type;
    damage_ = 1;
    switch (type)
    {
    case sword:
    case bomb:
        this->durability_ = 1;
        break;
    case arrow:
        this->durability_ = 3;
        break;
    default:
        break;
    }
}


Weapon::Weapon(WeaponType type, int damage)
{
    type_ = type;
    switch (type)
    {
    case sword:
        damage_ = damage * 2 / 10;
        this->durability_ = 1;
        break;
    case bomb:
        damage_ = damage;
        this->durability_ = 1;
        break;
    case arrow:
        damage_ = s_arrow_damage;
        this->durability_ = 3;
        break;
    default:
        break;
    }
}

// the smallest be the last stolen
bool Weapon::operator<(Weapon &other)
{
    if (this->type_ > other.type_) {
        return true;
    } else if (this->type_ == other.type_ && this->durability_ < other.durability_) {
        return true;
    }
    return false;
}

std::string Weapon::name(WeaponType type)
{
    switch (type)
    {
    case sword:     return "sword";
    case bomb:      return "bomb";
    case arrow:     return "arrow";
    default:        return "";
    }
}
