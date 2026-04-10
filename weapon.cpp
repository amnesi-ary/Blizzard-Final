#include "weapon.h"

int Weapon::use()
{
    if (this->type_ != sword) {
        this->durability_ -= 1;
    }
    return this->durability_;
}

int Weapon::damage_enemy(int strength)
{
    switch (this->type_)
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

int Weapon::damage_self(int strength)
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
    switch (type)
    {
    case sword:
    case bomb:
        this->durability_ = 1;
        break;
    case arrow:
        this->durability_ = 2;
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
