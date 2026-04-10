#ifndef HOME_H
#define HOME_H

#include "city.h"

enum HomeType { red, blue };

class Home : public City {
public:
    HomeType type_;
    int meta_health_;
    
    Home(HomeType type, int meta_health);
};

#endif