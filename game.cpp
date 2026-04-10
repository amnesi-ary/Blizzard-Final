#include <iostream>
#include <iomanip>
#include <algorithm>
#include "game.h"

void Blizzard::home_born()
{
    // red home
    auto rtype = red_warrior_order_.front();
    if (red_home_.meta_health_ >= init_health_[rtype]) { // check if ok
        red_home_.meta_health_ -= init_health_[rtype];
        warriors_.push_back(
            std::make_shared<Warrior>(rtype, &red_home_, red_idx_, init_health_[rtype], init_strength_[rtype])
        );
        red_idx_ += 1;
        red_home_.red_warrior_ = warriors_.back();

        red_warrior_order_.pop(); // won't do if unable to generate current
        red_warrior_order_.push(rtype);

        println(warriors_.back()->name() + " born");
        if (warriors_.back()->type_ == lion) {
            std::cout << "Its loyalty is " <<warriors_.back()->lion_loyalty_ << std::endl;
        }
    }

    // blue home
    auto btype = blue_warrior_order_.front();
    if (blue_home_.meta_health_ >= init_health_[btype]) { // check if ok
        blue_home_.meta_health_ -= init_health_[btype];
        warriors_.push_back(
            std::make_shared<Warrior>(btype, &blue_home_, blue_idx_, init_health_[btype], init_strength_[btype])
        );
        blue_idx_ += 1;
        blue_home_.blue_warrior_ = warriors_.back();

        blue_warrior_order_.pop();
        blue_warrior_order_.push(btype);

        println(warriors_.back()->name() + " born");
        if (warriors_.back()->type_ == lion) {
            std::cout << "Its loyalty is " <<warriors_.back()->lion_loyalty_ << std::endl;
        }
    }
}

void Blizzard::lion_escape()
{
    for (auto it = warriors_.begin(); it != warriors_.end(); ) {
        if ((*it)->type_ == lion && (*it)->lion_loyalty_ <= 0) {
            std::string name = (*it)->name();
            it = warriors_.erase(it);
            println(name + " ran away");
        } else {
            ++it;
        }
    }
}

void Blizzard::march()
{
    // special: no cities
    if (cities_.size() == 0) {
        move_warrior(red_home_.red_warrior_, blue_home_.red_warrior_, -1);
        move_warrior(blue_home_.blue_warrior_, red_home_.blue_warrior_, 0);
        return;
    }

    // move red warriors towards right
    move_warrior(cities_.back().red_warrior_, blue_home_.red_warrior_, -1);
    for (size_t i = cities_.size() - 1; i >= 1; --i) {
        move_warrior(cities_[i-1].red_warrior_, cities_[i].red_warrior_, i + 1);
    }
    move_warrior(red_home_.red_warrior_, cities_[0].red_warrior_, 1);    

    // move blue warriors towards left
    move_warrior(cities_[0].blue_warrior_, red_home_.blue_warrior_, 0);
    for (size_t i = 0; i + 1 < cities_.size(); ++i) {
        move_warrior(cities_[i+1].blue_warrior_, cities_[i].blue_warrior_, i + 1);
    }
    move_warrior(blue_home_.blue_warrior_, cities_.back().blue_warrior_, cities_.size() + 1);

    // report
    if (auto p = red_home_.blue_warrior_.lock()) {
        println(p->name() 
            + " reached red headquarter with " + std::to_string(p->health_) 
            + " elements and force " + std::to_string(p->strength_));
            println("red headquarter was taken");
    }
    for (auto& c : cities_) {
        if (auto p = c.red_warrior_.lock()) {
            println(p->name() 
            + " marched to " + c.name()
            + " with " + std::to_string(p->health_) 
            + " elements and force " + std::to_string(p->strength_));
        }
        if (auto p = c.blue_warrior_.lock()) {
            println(p->name() 
            + " marched to " + c.name()
            + " with " + std::to_string(p->health_) 
            + " elements and force " + std::to_string(p->strength_));
        }
    }
    if (auto p = blue_home_.red_warrior_.lock()) {
        println(p->name() 
            + " reached blue headquarter with " + std::to_string(p->health_) 
            + " elements and force " + std::to_string(p->strength_));
            println("blue headquarter was taken");
    }
}

// do nothing if a place doesn't have warrior
void Blizzard::move_warrior(std::weak_ptr<Warrior>& w, std::weak_ptr<Warrior>& place, int cc)
{
    if (auto p = w.lock()) {
        p->move();
        place = p;
        w.reset();
    }
}

void Blizzard::wolf_steal()
{
    for (auto &c : cities_) {
        wolf_steal(c);
    }
}

void Blizzard::wolf_steal(City &c)
{
    auto blue = c.blue_warrior_.lock();
    auto red = c.red_warrior_.lock();
    if (!blue || !red) {
        return;
    }
    if (blue->type_ != wolf && red->type_ != wolf) {
        return;
    }
    if (red->type_ == wolf && blue->type_ == wolf) {
        return;
    }

    if (red->type_ == wolf) {
        wolf_steal(red.get(), blue.get(), c);
    } else {
        wolf_steal(blue.get(), red.get(), c);
    }
}

void Blizzard::wolf_steal(Warrior *stealer, Warrior *other, City& c)
{
    std::sort(other->weapons_.begin(), other->weapons_.end());
    if (other->weapons_.empty()) {
        return ;
    }
    auto type = other->weapons_.back().type_;
    int counter = 0;
    while (!other->weapons_.empty() && stealer->weapons_.size() <= 10 && other->weapons_.back().type_ == type) {
        stealer->weapons_.push_back(other->weapons_.back());
        other->weapons_.pop_back();
        counter++;
    }
    std::sort(stealer->weapons_.begin(), stealer->weapons_.end());

    println(stealer->name() + " took "
    + std::to_string(counter) + ' ' + Weapon::name(type)
    + " from " + other->name()
    + " in " + c.name()
    );
}

void Blizzard::battle()
{
    for (auto& c : cities_) {
        battle(c);
    }

    // clean dead warriors
    clean_dead_warriors();
}

void Blizzard::battle(City &c)
{
    auto blue = c.blue_warrior_.lock();
    auto red = c.red_warrior_.lock();
    if (!blue || !red) {
        return ;
    }

    // battle start
    red->attack_init();
    blue->attack_init();
    
    int round = c.idx_ % 2 + 1;
    while (++round) { 
        // c odd: from 3, even: from 2
        std::pair<int, int> damage = {0, 0};

        if (round % 2 == 1) { // red attack
            damage = red->attack();
            blue->health_ -= damage.first;
            red->health_ -= damage.second;
        } else { //blue attack
            damage = blue->attack();
            red->health_ -= damage.first;
            blue->health_ -= damage.second;
        }

        // end battle?
        if (red->health_ <= 0 || blue->health_ <= 0) {
            break;
        }
        if (!red->has_attack_ability() && !blue->has_attack_ability()) {
            break;
        }
    }
    // end of battle

    // if both died
    if (red->health_ <= 0 && blue->health_ <= 0) {
        println("both " + red->name() + " and " + blue->name() + " died in " + c.name());
    
    } else {
        // winner grab weapons
        if (red->health_ <= 0) {
            battle_grab(blue.get(), red.get());
            println(blue->name() + " killed " + red->name() 
                + " in " + c.name() 
                + " remaining " + std::to_string(blue->health_) + " elements");
            if (blue->type_ == dragon) {
                println(blue->name() + " yelled in " + c.name());
            }
        } else if (blue->health_ <= 0) {
            battle_grab(red.get(), blue.get());
            println(red->name() + " killed " + blue->name() 
                + " in " + c.name() 
                + " remaining " + std::to_string(red->health_) + " elements");
            if (red->type_ == dragon) {
                println(red->name() + " yelled in " + c.name());
            }
        } else {
            // tie
            println("both " + red->name() + " and " + blue->name() + " were alive in " + c.name());
            if (red->type_ == dragon) {
                println(red->name() + " yelled in " + c.name());
            }
            if (blue->type_ == dragon) {
                println(blue->name() + " yelled in " + c.name());
            }
            
        }
    }

    // clean dead pointers
    if (red->health_ <= 0) {
        c.red_warrior_.reset();
    }
    if (blue->health_ <= 0) {
        c.blue_warrior_.reset();
    }
}

void Blizzard::battle_grab(Warrior *stealer, Warrior *other)
{
    std::sort(other->weapons_.begin(), other->weapons_.end());
    while (!other->weapons_.empty() && stealer->weapons_.size() <= 10) {
        stealer->weapons_.push_back(other->weapons_.back());
        other->weapons_.pop_back();
    }
    std::sort(stealer->weapons_.begin(), stealer->weapons_.end());
}

void Blizzard::clean_dead_warriors()
{
    for (auto it = warriors_.begin(); it != warriors_.end(); ) {
        if ((*it)->health_ <= 0) {
            it = warriors_.erase(it);
        } else {
            ++it;
        }
    }
}

void Blizzard::home_report_health_meta()
{
    println(std::to_string(red_home_.meta_health_) + " elements in red headquarter");
    println(std::to_string(blue_home_.meta_health_) + " elements in blue headquarter");
}

void Blizzard::warriors_report_weapons()
{
    warriors_report_weapons(red_home_);
    for (auto& c : cities_) {
        warriors_report_weapons(c);
    }
    warriors_report_weapons(blue_home_);
}

void Blizzard::warriors_report_weapons(City &c)
{
    if (auto p = c.red_warrior_.lock()) {
        println(p->name() + " has " + p->report());
    }
    if (auto p = c.blue_warrior_.lock()) {
        println(p->name() + " has " + p->report());
    }
}

void Blizzard::main_loop()
{
    while (!t_finished_) {
        switch (t_minute_) {
        case 0:
            home_born();
            t_minute_ = 5;
            break;
        case 5:
            lion_escape();
            t_minute_ = 10;
            break;
        case 10:
            march();
            check_status();
            t_minute_ = 35;
            break;
        case 35:
            wolf_steal();
            t_minute_ = 40;
            break;
        case 40:
            battle();
            t_minute_ = 50;
            break;
        case 50:
            home_report_health_meta();
            t_minute_ = 55;
            break;
        case 55:
            warriors_report_weapons();
            t_minute_ = 0;
            t_hour_++;
            break;
        default:
            break;
        }
        check_status();
    }
}

void Blizzard::check_status()
{
    // home taken check
    if (red_home_.blue_warrior_.lock() || blue_home_.red_warrior_.lock()) {
        t_finished_ = true;
    }

    // time check
    if (t_hour_ > stop_t_hour_ || (t_hour_ == stop_t_hour_ && t_minute_ > stop_t_minute_)) {
        // println("time limit exceeded");
        t_finished_ = true;
    }
}

Blizzard::Blizzard(int init_health_meta, int city_count, int lion_loyalty_decay, int stop_time)
    : red_home_(red, init_health_meta)
    , blue_home_(blue, init_health_meta)
    , red_idx_(1)
    , blue_idx_(1)
    , t_hour_(0)
    , t_minute_(0)
    , t_finished_(false)
{
    for (int i = 0; i < city_count; i++) {
        this->cities_.push_back(City(i + 1)); // index from 1
    }

    Warrior::lion_loyalty_decay_ = lion_loyalty_decay;

    red_warrior_order_ = std::queue<WarriorType>(
        std::deque<WarriorType> { iceman, lion, wolf, ninja, dragon }
    );

    blue_warrior_order_ = std::queue<WarriorType>(
        std::deque<WarriorType> { lion, dragon, ninja, iceman, wolf }
    );

    // calculate stop time
    this->stop_t_hour_ = (int)(stop_time / 60);
    this->stop_t_minute_ = stop_time % 60;
}

void Blizzard::set_init_health(std::map<WarriorType, int> init_health)
{
    init_health_ = init_health;
}

void Blizzard::set_init_strength(std::map<WarriorType, int> init_strength)
{
    init_strength_ = init_strength;
}

void Blizzard::println(std::string s)
{
    std::cout 
        << std::setfill('0') << std::setw(3) << t_hour_ << ':'
        << std::setw(2) << t_minute_ << ' '
        << s << std::endl;
}
