#include "Factory.h"
#include <string>

static NPCType random_type(std::mt19937& rng) {
    std::uniform_int_distribution<int> d(0, 2);
    int v = d(rng);
    if (v == 0) return NPCType::Orc;
    if (v == 1) return NPCType::Bear;
    return NPCType::Squirrel;
}

NPC NPCFactory::make_random(int id, int max_x, int max_y) {
    std::uniform_int_distribution<int> dx(0, max_x - 1);
    std::uniform_int_distribution<int> dy(0, max_y - 1);

    NPCType t = random_type(rng);
    std::string name = std::string(type_name(t)) + "_" + std::to_string(id);
    return NPC{name, t, dx(rng), dy(rng)};
}
