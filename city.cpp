#include "city.h"

City::City(int idx) 
    : idx_(idx)
    , flag_(whitef)
    , meta_health_(0)
    , last_result_(whitef)
    , round_result_(whitef)
{
    this->blue_warrior_ = std::weak_ptr<Warrior>();
    this->red_warrior_ = std::weak_ptr<Warrior>();
}

std::string City::name()
{
    std::string buf = "city " + std::to_string(idx_);
    return buf;
}

void City::generate_meta()
{
    meta_health_ += 10;
}

std::string City::flag_name()
{
    if (flag_ == redf) {
        return "red flag";
    }
    return "blue flag";
}
