#include <iostream>
#include <map>
#include "game.h"

std::map<WarriorType, int> init_health;
std::map<WarriorType, int> init_strength;

int main()
{
    int t; std::cin >> t;
    for (int idx = 1; idx <= t; idx++) {
        std::cout << "Case " << idx << ":" << std::endl;

        int M, N, R, K, T; 
        init_health.clear();
        init_strength.clear();
        std::cin >> M >> N >> R >> K >> T;
        Blizzard game = Blizzard(M, N, K, T);
        Weapon::s_arrow_damage = R;
        
        int temp = 0;
        for (int i = 0; i < 5; i++) {
            std::cin >> temp;
            init_health.insert({WarriorType(i), temp});
            // std::cout << init_health[WarriorType(i)] << std::endl;
        }
        for (int i = 0; i < 5; i++) {
            std::cin >> temp;
            init_strength.insert({WarriorType(i), temp});
        }

        game.set_init_health(init_health);
        game.set_init_strength(init_strength);

        game.main_loop();
    }
    return 0;
}
