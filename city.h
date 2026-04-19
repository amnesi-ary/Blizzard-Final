#ifndef CITY_H
#define CITY_H

#include <vector>
#include <string>
#include <memory>

class Warrior;

enum FlagType { redf, bluef, whitef }; 

class City {
public:
    int idx_; 
    int meta_health_;
    FlagType flag_;
    FlagType last_result_;
    FlagType round_result_;

    std::weak_ptr<Warrior> red_warrior_;
    std::weak_ptr<Warrior> blue_warrior_;

    void generate_meta();

    City(int idx);
    std::string name();
    std::string flag_name();
};


#endif