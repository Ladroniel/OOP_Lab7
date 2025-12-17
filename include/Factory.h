#pragma once
#include "NPC.h"
#include <random>

class NPCFactory {
public:
    explicit NPCFactory(std::uint32_t seed = std::random_device{}()) : rng(seed) {}
    NPC make_random(int id, int max_x, int max_y);

private:
    std::mt19937 rng;
};
