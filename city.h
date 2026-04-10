#ifndef CITY_H
#define CITY_H

#include <vector>
#include <string>
#include <memory>

class Warrior;

class City {
public:
    int idx_; 
    std::weak_ptr<Warrior> red_warrior_;
    std::weak_ptr<Warrior> blue_warrior_;

    City(int idx);
    std::string name();
};


#endif