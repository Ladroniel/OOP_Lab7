#pragma once
#include "NPC.h"
#include "Factory.h"
#include "Visitors.h"
#include "Observers.h"

#include <vector>
#include <shared_mutex>
#include <queue>
#include <condition_variable>
#include <atomic>
#include <memory>
#include <mutex>
#include <thread>

struct FightTask {
    std::size_t a;
    std::size_t b;
};

class World {
public:
    static constexpr int MAP_W = 100;
    static constexpr int MAP_H = 100;

    explicit World(std::mutex& cout_mtx);

    void init_random(std::size_t count);
    void start();
    void stop();
    void join();

    void print_map();
    void print_survivors();

private:
    void movement_loop();
    void battle_loop();

    static int clamp(int v, int lo, int hi);
    static int dist2(int ax, int ay, int bx, int by);

    void enqueue_fight(std::size_t i, std::size_t j);
    bool pop_fight(FightTask& out);

private:
    std::vector<NPC> npcs;
    mutable std::shared_mutex world_mtx;

    std::queue<FightTask> fight_q;
    std::mutex fight_mtx;
    std::condition_variable fight_cv;

    std::atomic<bool> running{false};

    std::thread mover;
    std::thread fighter;

    NPCFactory factory;
    FightVisitor rules;

    std::mutex& cout_mtx_ref;
    std::vector<std::unique_ptr<Observer>> observers;
};
