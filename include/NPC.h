#pragma once
#include <string>
#include <atomic>
#include <cstdint>

enum class NPCType : std::uint8_t {
    Orc,
    Bear,
    Squirrel,
    Druid
};

struct NPCParams {
    int move_dist;
    int kill_dist;
    char symbol;
};

const char* type_name(NPCType t);
NPCParams type_params(NPCType t);

struct NPC {
    std::string name;
    NPCType type{};
    int x{};
    int y{};
    std::atomic<bool> alive{true};

    NPC() = default;

    NPC(std::string n, NPCType t, int xx, int yy)
        : name(std::move(n)), type(t), x(xx), y(yy), alive(true) {}

    NPC(const NPC& other)
        : name(other.name),
          type(other.type),
          x(other.x),
          y(other.y),
          alive(other.alive.load()) {}

    NPC& operator=(const NPC& other) {
        if (this == &other) return *this;
        name = other.name;
        type = other.type;
        x = other.x;
        y = other.y;
        alive.store(other.alive.load());
        return *this;
    }

    // MOVE
    NPC(NPC&& other) noexcept
        : name(std::move(other.name)),
          type(other.type),
          x(other.x),
          y(other.y),
          alive(other.alive.load()) {}

    NPC& operator=(NPC&& other) noexcept {
        if (this == &other) return *this;
        name = std::move(other.name);
        type = other.type;
        x = other.x;
        y = other.y;
        alive.store(other.alive.load());
        return *this;
    }

    int move_dist() const { return type_params(type).move_dist; }
    int kill_dist() const { return type_params(type).kill_dist; }
    char symbol() const { return type_params(type).symbol; }
};

