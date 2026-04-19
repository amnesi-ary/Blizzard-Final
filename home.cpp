#include "home.h"

Home::Home(HomeType type, int meta_health)
    : City(0)
    , type_(type)
    , enemy_count_(0)
{
    meta_health_ = meta_health;
    if (type == red) {
        idx_ = 0;
        flag_ = redf;
    } else {
        idx_ = -1;
        flag_ = bluef;
    }
}