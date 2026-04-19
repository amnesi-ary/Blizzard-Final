#ifndef GAME_H
#define GAME_H

#include <vector>
#include <memory>
#include <queue>
#include <map>
#include <string>
#include "city.h"
#include "home.h"
#include "warrior.h"
#include "weapon.h"

class Blizzard {

public:
    
    int t_hour_;
    int t_minute_;
    int t_finished_;

    Home                 red_home_;
    Home                 blue_home_;
    std::vector<City>    cities_;
    std::vector<std::shared_ptr<Warrior>> warriors_;
    

    int red_idx_; // from 1
    int blue_idx_;

    std::queue<WarriorType> red_warrior_order_;
    std::queue<WarriorType> blue_warrior_order_;

    std::map<WarriorType, int> init_health_;
    std::map<WarriorType, int> init_strength_;

    int stop_t_hour_;
    int stop_t_minute_;

    void home_born();

    void lion_escape();

    void march();
    bool move_warrior(std::weak_ptr<Warrior>& w, std::weak_ptr<Warrior>& place, int cc);

    void city_generate_meta();

    void city_send_meta();

    // deprecated
    void wolf_steal();
    void wolf_steal(City &c);
    void wolf_steal(Warrior* stealer, Warrior* other, City &c);

    void arrow_war();
    void arrow_war(std::shared_ptr<Warrior> shot, std::shared_ptr<Warrior> other);

    void bomb_war();
    void bomb_war(City &c);

    void battle();
    void battle(City &c);
    void battle_reward(std::shared_ptr<Warrior> winner, std::shared_ptr<Warrior> other, City &c, bool yell = true);
    void battle_punish(std::shared_ptr<Warrior> loser, std::shared_ptr<Warrior> other, City &c, bool yell = true);
    void battle_grab(Warrior* stealer, Warrior* other);

    void clean_dead_warriors();
    void clean_dead_pointers();

    void home_report_health_meta();

    void warriors_report_weapons();
    void warriors_report_weapons(City &c);
    
    void main_loop();
    void check_status();

    Blizzard(
        int init_health_meta,
        int city_count,
        int lion_loyalty_decay,
        int stop_time
    );

    void set_init_health(std::map<WarriorType, int> init_health);
    void set_init_strength(std::map<WarriorType, int> init_strength);

    void println(std::string s);
};

#endif