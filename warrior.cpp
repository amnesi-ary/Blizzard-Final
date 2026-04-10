#include <algorithm>
#include <iostream>
#include "warrior.h"

int Warrior::lion_loyalty_decay_ = 0;

void Warrior::attack_init()
{
    std::sort(
        weapons_.begin(), 
        weapons_.end(), 
        [](Weapon a, Weapon b) {
            if (a.type_ < b.type_) {
                return true;
            }
            if (a.durability_ < b.durability_) {
                return true;
            }
            return false;
        }
    );
    current_weapon_ = 0;
}

std::pair<int, int> Warrior::attack()
{
    if (weapons_.empty()) {
        return {0, 0};
    }
    auto& w = weapons_[current_weapon_];
    
    int de = w.damage_enemy(strength_);
    int ds = w.damage_self(strength_);

    // ninja won't get hurt from their bombs
    if (type_ == ninja) {
        ds = 0;
    }

    // weapons wear out
    w.use();

    // check if weapon is damaged
    if (w.durability_ <= 0) {
        weapons_.erase(weapons_.begin() + current_weapon_);
        if (weapons_.size()) {
            current_weapon_ = current_weapon_ % weapons_.size();
        }
    } else {
        current_weapon_ = (current_weapon_ + 1) % weapons_.size();
    }
    return {de, ds};
}

bool Warrior::has_attack_ability()
{
    // have no weapon
    if (weapons_.empty()) {
        return false;
    }

    // have no weapon except swords, which cause 0 damage
    bool flag = false;
    for (auto& w : weapons_) {
        if (w.type_ != sword) {
            flag = true;
            break;
        }
        if (w.damage_enemy(strength_)) {
            flag = true;
            break;
        }
    }
    return flag;
}

void Warrior::check_weapon()
{
    weapons_.erase(std::remove_if(
        weapons_.begin(),
        weapons_.end(),
        [](Weapon x) { return x.durability_ <= 0; }
    ), weapons_.end());
}

void Warrior::move()
{
    switch (type_)
    {
    case lion:
        lion_loyalty_ -= lion_loyalty_decay_;
        break;
    case iceman:
        health_ -= (int)(health_ / 10);
        break;
    default:
        break;
    }
    return ;
}

Warrior::Warrior(WarriorType type, Home* party, int idx, int health, int strength)
    : type_(type)
    , home_(party)
    , idx_(idx)
    , health_(health)
    , strength_(strength)
    , current_weapon_(0)
{
    // lion kit
    lion_loyalty_ = home_->meta_health_;
    // get initial weapon
    switch (type)
    {
    case dragon:
    case iceman:
    case lion:
        weapons_.push_back(Weapon(WeaponType(idx % 3)));
        break;
    case ninja:
        weapons_.push_back(Weapon(WeaponType(idx % 3)));
        weapons_.push_back(Weapon(WeaponType((idx + 1) % 3)));
        std::sort(weapons_.begin(), weapons_.end());
        break;
    }
}

// <home> <type> <idx>
std::string Warrior::name()
{
    std::string buf = "";
    switch (home_->type_) {
    case red:       buf += "red"; break;
    case blue:      buf += "blue"; break;
    }
    buf += ' ';
    switch (type_)
    {
    case dragon:    buf += "dragon"; break;
    case ninja:     buf += "ninja"; break;
    case iceman:    buf += "iceman"; break;
    case lion:      buf += "lion"; break;
    case wolf:      buf += "wolf"; break;
    }
    buf += ' ';
    buf += std::to_string(idx_);
    return buf;
}

std::string Warrior::report()
{
    std::string buf = "";
    int nums[3] = {0, 0, 0};
    for (const auto& w : weapons_) {
        nums[w.type_]++;
    }
    buf = std::to_string(nums[0]) + " sword " 
        + std::to_string(nums[1]) + " bomb " 
        + std::to_string(nums[2]) + " arrow and " 
        + std::to_string(health_) + " elements";
    // 2 sword 3 bomb 0 arrow and 7 elements
    return buf;
}
