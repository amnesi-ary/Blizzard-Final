#include <algorithm>
#include <iostream>
#include <map>
#include "warrior.h"

int Warrior::lion_loyalty_decay_ = 0;

void Warrior::attack_init()
{
}

std::pair<int, int> Warrior::attack()
{
    // get sword
    if (weapons_[sword].type_ == empty) {
        return {strength_, 0};
    }
    auto& w = weapons_[sword];

    // weapons wear out
    int d = w.use();

    // check if weapon is damaged
    if (w.damage_ == 0) {
        w.type_ = empty;
    }
    
    return {strength_, d};
}

bool Warrior::has_attack_ability()
{
    return true;
}

void Warrior::check_weapon()
{
    if (weapons_[sword].damage_ == 0) {
        weapons_[sword].type_ = empty;
    }
}

void Warrior::move()
{
    switch (type_)
    {
    case iceman:
        // first step
        if (iceman_steps_ == 0) {
            iceman_steps_ += 1;
            break;
        }
        // second step
        if (health_ <= 9) {
            health_ = 1;
        } else {
            health_ -= 9;
        }
        strength_ += 20;
        iceman_steps_ = 0;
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
    // dragon kit
    dragon_morale_ = (double)home_->meta_health_ / init_health[dragon];
    
    // lion kit
    lion_loyalty_ = home_->meta_health_;

    // iceman kit
    iceman_steps_ = 0;

    // get initial weapon
    weapons_.push_back(Weapon(empty));
    weapons_.push_back(Weapon(empty));
    weapons_.push_back(Weapon(empty));

    switch (type)
    {
    case dragon:
    case iceman:
        weapons_[idx % 3] = Weapon(WeaponType(idx % 3), strength_);
        break;
    case ninja:
        weapons_[idx % 3] = Weapon(WeaponType(idx % 3), strength_);
        weapons_[(idx + 1) % 3] = Weapon(WeaponType((idx + 1) % 3), strength_);
        break;
    }
    check_weapon();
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
    std::vector<std::string> pool;
    
    if (weapons_[sword].type_ != empty) {
        pool.push_back("sword(" + std::to_string(weapons_[sword].damage_) + ")");
    }
    if (weapons_[bomb].type_ != empty) {
        pool.push_back("bomb");
    }
    if (weapons_[arrow].type_ != empty) {
        pool.push_back("arrow(" + std::to_string(weapons_[arrow].durability_) + ")");
    }
    if (pool.empty()) {
        return "no weapon";
    }
    while (!pool.empty()) {
        if (!buf.empty()) {
            buf = buf + "," + pool.back();
            pool.pop_back();
        } else {
            buf += pool.back();
            pool.pop_back();
        }
    }
    return buf;
}

bool Warrior::died()
{
    return health_ <= 0;
}

int Warrior::damage()
{
    if (weapons_[sword].type_ == empty) {
        return strength_ + 0;
    }
    return strength_ + weapons_[sword].damage_;
}

int Warrior::shot()
{
    if (weapons_[arrow].type_ == empty) {
        return 0;
    }
    int d = weapons_[arrow].use();
    if (weapons_[arrow].durability_ <= 0) {
        weapons_[arrow].type_ = empty;
    }
    return d;
}

void Warrior::dragon_morale_change(bool is_winner)
{
    if (is_winner) {
        dragon_morale_ += 0.2;
    } else {
        dragon_morale_ -= 0.2;
    }
}
