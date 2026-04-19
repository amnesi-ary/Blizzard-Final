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
            std::cout << "Its loyalty is " << warriors_.back()->lion_loyalty_ << std::endl;
        }
        if (warriors_.back()->type_ == dragon) {
            std::cout << "Its morale is " << std::fixed << std::setprecision(2) << warriors_.back()->dragon_morale_ << std::endl;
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
            std::cout << "Its loyalty is " << warriors_.back()->lion_loyalty_ << std::endl;
        }
        if (warriors_.back()->type_ == dragon) {
            std::cout << "Its morale is " << std::fixed << std::setprecision(2) << warriors_.back()->dragon_morale_ << std::endl;
        }
    }
}

void Blizzard::lion_escape()
{
    if (auto w = red_home_.red_warrior_.lock()) {
        if (w->type_ == lion && w->lion_loyalty_ <= 0) {
            println(w->name() + " ran away");
        }
    }
    for (auto& c : cities_) {
        if (auto w = c.red_warrior_.lock()) {
            if (w->type_ == lion && w->lion_loyalty_ <= 0) {
                println(w->name() + " ran away");
            }
        }
        if (auto w = c.blue_warrior_.lock()) {
            if (w->type_ == lion && w->lion_loyalty_ <= 0) {
                println(w->name() + " ran away");
            }
        }
    }
    if (auto w = blue_home_.blue_warrior_.lock()) {
        if (w->type_ == lion && w->lion_loyalty_ <= 0) {
            println(w->name() + " ran away");
        }
    }
    for (auto it = warriors_.begin(); it != warriors_.end(); ) {
        if ((*it)->type_ == lion && (*it)->lion_loyalty_ <= 0) {
            it = warriors_.erase(it);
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
        red_home_.enemy_count_ += 1;
        red_home_.arrived_enemy = red_home_.blue_warrior_;
        red_home_.blue_warrior_.reset(); // clean arrived warrior
        if (red_home_.enemy_count_ >= 2) {
            println("red headquarter was taken");
        }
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
        blue_home_.enemy_count_ += 1;
        blue_home_.arrived_enemy = blue_home_.red_warrior_;
        blue_home_.red_warrior_.reset(); // clean arrived warrior
        if (blue_home_.enemy_count_ >= 2) {
            println("blue headquarter was taken");
        }
    }
}

// do nothing if a place doesn't have warrior
bool Blizzard::move_warrior(std::weak_ptr<Warrior>& w, std::weak_ptr<Warrior>& place, int cc)
{
    if (auto p = w.lock()) {
        p->move();
        place = p;
        w.reset();
        return true;
    }
    return false;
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
    // battle in cities
    for (auto& c : cities_) {
        battle(c);
    }

    // reward in order
    // red: from big to small
    for (auto it = cities_.rbegin(); it != cities_.rend(); ++it) {
        if (it->round_result_ == redf) {
            auto w = it->red_warrior_.lock();
            if (w) {
                w->health_ += 8;
                red_home_.meta_health_ -= 8;
            }
        }
    }
    // blue: from small to big
    for (auto it = cities_.begin(); it != cities_.end(); ++it) {
        if (it->round_result_ == bluef) {
            auto w = it->blue_warrior_.lock();
            if (w) {
                w->health_ += 8;
                blue_home_.meta_health_ -= 8;
            }
        }
    }

    // home fetch elements truth
    for (auto& c : cities_) {
        if (c.round_result_ == redf) {
            auto w = c.red_warrior_.lock();
            if (w && c.meta_health_ > 0) {
                red_home_.meta_health_ += c.meta_health_;
                // println(w->name() 
                //     + " earned " + std::to_string(c.meta_health_)
                //     + " elements for his headquarter");
                c.meta_health_ = 0;
            }
        }
        if (c.round_result_ == bluef) {
            auto w = c.blue_warrior_.lock();
            if (w && c.meta_health_ > 0) {
                blue_home_.meta_health_ += c.meta_health_;
                // println(w->name() 
                //     + " earned " + std::to_string(c.meta_health_)
                //     + " elements for his headquarter");
                c.meta_health_ = 0;
            }
        }
    }
    

    // clean dead warriors
    clean_dead_warriors();
}

void Blizzard::battle(City &c)
{
    std::shared_ptr<Warrior> firstw, secondw;
    if (c.flag_ == redf                             // city has red flag
        || (c.flag_ == whitef && c.idx_ % 2 == 1)   // or no flag odd idx
    ) {
        firstw = c.red_warrior_.lock();
        secondw = c.blue_warrior_.lock();
    } else {
        firstw = c.blue_warrior_.lock();
        secondw = c.red_warrior_.lock();
    }

    if (!firstw || !secondw) {
        c.round_result_ = whitef;
        return ;
    }

    // check if someone has died
    if (firstw->health_ <= 0 && secondw->health_ > 0) {
        // second win
        battle_reward(secondw, firstw, c, false);
        c.round_result_ = secondw->home_->flag_;
        return ;
    } else if (firstw->health_ > 0 && secondw->health_ <= 0) {
        // first win
        battle_reward(firstw, secondw, c);
        c.round_result_ = firstw->home_->flag_;
        return ;
    } else if (firstw->health_ <= 0 && secondw->health_ <= 0) {
        c.round_result_ = whitef;
        return ;
    }

    // battle start

    auto fcopy = *firstw;
    auto scopy = *secondw;

    // first attack
    auto d1 = firstw->attack();
    secondw->health_ -= d1.first + d1.second;
    println(firstw->name() + " attacked " + secondw->name()
        + " in " + c.name()
        + " with " + std::to_string(firstw->health_) + " elements"
        + " and force " + std::to_string(firstw->strength_));
    // first win
    if (secondw->health_ <= 0) { 
        println(secondw->name() + " was killed in " + c.name());
        c.round_result_ = firstw->home_->flag_;
        battle_reward(firstw, secondw, c);
        // lion
        if (secondw->type_ == lion) {
            firstw->health_ += scopy.health_;
        }
        return ;
    }

    // fight back if not ninja
    if (secondw->type_ != ninja) {
        auto d2 = secondw->attack();
        firstw->health_ -= d2.first / 2 + d2.second;
        println(secondw->name() + " fought back against " + firstw->name()
            + " in " + c.name());
    }
    // second win ...
    if (firstw->health_ <= 0) {
        println(firstw->name() + " was killed in " + c.name());
        c.round_result_ = secondw->home_->flag_;
        battle_reward(secondw, firstw, c, false);
        // lion
        if (firstw->type_ == lion) {
            secondw->health_ += fcopy.health_;
        }
        return ;
    }
    // ... or tie
    battle_punish(firstw, secondw, c);
    battle_punish(secondw, firstw, c, false);
    c.round_result_ = whitef;
    c.last_result_ = whitef;

    // end of battle

    // clean dead pointers
    // there is no need because clean-up will be completed later
    return ;
}

void Blizzard::battle_reward(std::shared_ptr<Warrior> winner, std::shared_ptr<Warrior> other, City &c, bool yell)
{
    // dragon yell
    if (winner->type_ == dragon) {
        winner->dragon_morale_change(true);
        if (yell && winner->dragon_morale_ > 0.8) {
            println(winner->name() + " yelled in " + c.name());
        }
    }

    // wolf steal
    if (winner->type_ == wolf) {
        battle_grab(&*winner, &*other);
    }

    // fake gain elements
    println(winner->name() 
        + " earned " + std::to_string(c.meta_health_)
        + " elements for his headquarter");

    // city flag
    if (c.last_result_ == winner->home_->flag_) {
        if (c.flag_ != winner->home_->flag_) {
            c.flag_ = winner->home_->flag_;
            println(c.flag_name() + " raised in " + c.name());
        }
    }
    c.last_result_ = winner->home_->flag_;
}

void Blizzard::battle_punish(std::shared_ptr<Warrior> loser, std::shared_ptr<Warrior> other, City &c, bool yell)
{
    // dragon
    if (loser->type_ == dragon) {
        loser->dragon_morale_change(false);
        if (yell && loser->dragon_morale_ > 0.8) {
            println(loser->name() + " yelled in " + c.name());
        }
    }
    // lion
    if (loser->type_ == lion) {
        loser->lion_loyalty_ -= loser->lion_loyalty_decay_;
    }
}

void Blizzard::arrow_war()
{
    // pos 0
    auto w = red_home_.red_warrior_.lock();
    auto v = cities_[0].blue_warrior_.lock();
    if (w && v) {
        arrow_war(w, v);
    }
    // in cities
    for (auto it = cities_.begin(); it != cities_.end(); ++it) {
        if (std::next(it) != cities_.end()) {
            auto w = it->red_warrior_.lock();
            auto v = std::next(it)->blue_warrior_.lock();
            if (w && v) {
                arrow_war(w, v);
            }
        }
        if (it != cities_.begin()) {
            auto w = it->blue_warrior_.lock();
            auto v = std::prev(it)->red_warrior_.lock();
            if (w && v) {
                arrow_war(w, v);
            }
        }
    }
    // pos -1
    w = blue_home_.blue_warrior_.lock();
    v = cities_.back().red_warrior_.lock();
    if (w && v) {
        arrow_war(w, v);
    }
}

void Blizzard::arrow_war(std::shared_ptr<Warrior> shot, std::shared_ptr<Warrior> other)
{
    int d = shot->shot();
    if (d == 0) {
        return ;
    }
    other->health_ -= d;
    if (other->health_ <= 0) {
        println(shot->name() + " shot and killed " + other->name());
    } else {
        println(shot->name() + " shot");
    }
}

void Blizzard::bomb_war()
{
    for (auto& c : cities_) {
        bomb_war(c);
    }
}

void Blizzard::bomb_war(City &c)
{
    std::shared_ptr<Warrior> firstw, secondw;
    if (c.flag_ == redf                             // city has red flag
        || (c.flag_ == whitef && c.idx_ % 2 == 1)   // or no flag odd idx
    ) {
        firstw = c.red_warrior_.lock();
        secondw = c.blue_warrior_.lock();
    } else {
        firstw = c.blue_warrior_.lock();
        secondw = c.red_warrior_.lock();
    }

    if (!firstw || !secondw || firstw->died() || secondw->died()) {
        return ;
    }

    if (firstw->damage() >= secondw->health_ 
        && secondw->weapons_[bomb].type_ != empty) {
        // secondw use bomb
        firstw->health_ = -1;
        secondw->health_ = -1;
        println(secondw->name() + " used a bomb and killed " + firstw->name());
        return ;
    }

    if (firstw->damage() < secondw->health_
        && secondw->type_ != ninja
        && secondw->damage() / 2 >= firstw->health_
        && firstw->weapons_[bomb].type_ != empty) {
        // firstw use bomb
        firstw->health_ = -1;
        secondw->health_ = -1;
        println(firstw->name() + " used a bomb and killed " + secondw->name());
        return ;
    }
}

void Blizzard::battle_grab(Warrior *stealer, Warrior *other)
{
    for (int i = 0; i < 3; i++) {
        if (stealer->weapons_[i].type_ == empty) {
            stealer->weapons_[i] = other->weapons_[i];
            other->weapons_[i].type_ = empty;
        }
    }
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
    for (auto& c : cities_) {
        if (auto p = c.red_warrior_.lock()) {
            println(p->name() + " has " + p->report());
        }
    }
    if (auto p = blue_home_.arrived_enemy.lock()) {
        println(p->name() + " has " + p->report());
    }

    if (auto p = red_home_.arrived_enemy.lock()) {
        println(p->name() + " has " + p->report());
    }
    for (auto& c : cities_) {
        if (auto p = c.blue_warrior_.lock()) {
            println(p->name() + " has " + p->report());
        }
    }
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
            t_minute_ = 20;
            break;
        case 20:
            city_generate_meta();
            t_minute_ = 30;
            break;
        case 30:
            city_send_meta();
            t_minute_ = 35;
            break;
        case 35:
            arrow_war();
            t_minute_ = 38;
            break;
        case 38:
            bomb_war();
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
    if (red_home_.enemy_count_ >= 2 || blue_home_.enemy_count_ >= 2) {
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
        cities_.push_back(City(i + 1)); // index from 1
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

void Blizzard::city_generate_meta()
{
    for (auto& c : cities_) {
        c.generate_meta();
    }
}

void Blizzard::city_send_meta()
{
    for (auto& c : cities_) {
        if (!c.red_warrior_.expired() && c.blue_warrior_.expired()) {
            red_home_.meta_health_ += c.meta_health_;
            println(c.red_warrior_.lock()->name() 
                + " earned " + std::to_string(c.meta_health_) + " elements for his headquarter");
            c.meta_health_ = 0;
        }
        if (c.red_warrior_.expired() && !c.blue_warrior_.expired()) {
            blue_home_.meta_health_ += c.meta_health_;
            println(c.blue_warrior_.lock()->name() 
                + " earned " + std::to_string(c.meta_health_) + " elements for his headquarter");
            c.meta_health_ = 0;
        }
    }
}
