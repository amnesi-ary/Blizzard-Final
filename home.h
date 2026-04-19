#ifndef HOME_H
#define HOME_H

#include <string>
#include <memory>
#include "city.h"

enum HomeType { red, blue };

class Home : public City {
public:
    HomeType type_;
    int enemy_count_;
    // int meta_health_; // moved to parent class

    std::weak_ptr<Warrior> arrived_enemy;
    
    Home(HomeType type, int meta_health);
};

#endif