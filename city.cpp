#include "city.h"

City::City(int idx) 
    : idx_(idx)
{
    this->blue_warrior_ = std::weak_ptr<Warrior>();
    this->red_warrior_ = std::weak_ptr<Warrior>();
}

std::string City::name()
{
    std::string buf = "city " + std::to_string(idx_);
    return buf;
}
