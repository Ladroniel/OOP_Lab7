#include "World.h"
#include <iostream>
#include <chrono>
#include <random>
#include <unordered_set>

World::World(std::mutex& cout_mtx) : cout_mtx_ref(cout_mtx) {
    observers.emplace_back(std::make_unique<ConsoleObserver>(cout_mtx_ref));
    observers.emplace_back(std::make_unique<FileObserver>("log.txt"));
}

int World::clamp(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

int World::dist2(int ax, int ay, int bx, int by) {
    int dx = ax - bx;
    int dy = ay - by;
    return dx * dx + dy * dy;
}

void World::init_random(std::size_t count) {
    std::unique_lock lock(world_mtx);
    npcs.clear();
    npcs.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        npcs.emplace_back(factory.make_random(static_cast<int>(i), MAP_W, MAP_H));
    }
}

void World::start() {
    running.store(true);
    mover = std::thread([this]{ movement_loop(); });
    fighter = std::thread([this]{ battle_loop(); });
}

void World::stop() {
    running.store(false);
    fight_cv.notify_all();
}

void World::join() {
    if (mover.joinable()) mover.join();
    if (fighter.joinable()) fighter.join();
}

void World::enqueue_fight(std::size_t i, std::size_t j) {
    {
        std::lock_guard lg(fight_mtx);
        fight_q.push(FightTask{i, j});
    }
    fight_cv.notify_one();
}

bool World::pop_fight(FightTask& out) {
    std::unique_lock lk(fight_mtx);
    fight_cv.wait(lk, [&]{ return !running.load() || !fight_q.empty(); });

    if (!fight_q.empty()) {
        out = fight_q.front();
        fight_q.pop();
        return true;
    }
    return false;
}

void World::movement_loop() {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> step_dir(-1, 1);

    while (running.load()) {
        {
            std::unique_lock lock(world_mtx);
            for (auto& n : npcs) {
                if (!n.alive.load()) continue;

                int dx = step_dir(rng) * n.move_dist();
                int dy = step_dir(rng) * n.move_dist();

                n.x = clamp(n.x + dx, 0, MAP_W - 1);
                n.y = clamp(n.y + dy, 0, MAP_H - 1);
            }
        }

        std::unordered_set<std::uint64_t> seen;
        {
            std::shared_lock lock(world_mtx);
            const std::size_t n = npcs.size();

            for (std::size_t i = 0; i < n; ++i) {
                if (!npcs[i].alive.load()) continue;

                for (std::size_t j = i + 1; j < n; ++j) {
                    if (!npcs[j].alive.load()) continue;

                    const int d2 = dist2(npcs[i].x, npcs[i].y, npcs[j].x, npcs[j].y);
                    const int ki = npcs[i].kill_dist();
                    const int kj = npcs[j].kill_dist();
                    const int k = (ki < kj) ? ki : kj;

                    if (d2 <= k * k) {
                        std::uint64_t key = (static_cast<std::uint64_t>(i) << 32) |
                                            static_cast<std::uint64_t>(j);
                        if (seen.insert(key).second) {
                            enqueue_fight(i, j);
                        }
                    }
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void World::battle_loop() {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> d6(1, 6);

    while (running.load()) {
        FightTask t{};
        if (!pop_fight(t)) continue;

        std::unique_lock lock(world_mtx);

        if (t.a >= npcs.size() || t.b >= npcs.size()) continue;

        NPC& A = npcs[t.a];
        NPC& B = npcs[t.b];

        if (!A.alive.load() || !B.alive.load()) continue;

        const bool A_can = rules.can_kill(A.type, B.type);
        const bool B_can = rules.can_kill(B.type, A.type);

        if (!A_can && !B_can) continue;

        if (A_can && A.alive.load() && B.alive.load()) {
            int attack = d6(rng);
            int defense = d6(rng);
            if (attack > defense) {
                B.alive.store(false);
                for (auto& obs : observers) obs->on_kill(A.name, B.name);
            }
        }

        if (B_can && A.alive.load() && B.alive.load()) {
            int attack = d6(rng);
            int defense = d6(rng);
            if (attack > defense) {
                A.alive.store(false);
                for (auto& obs : observers) obs->on_kill(B.name, A.name);
            }
        }
    }
}

void World::print_map() {
    std::vector<std::string> grid(MAP_H, std::string(MAP_W, '.'));

    {
        std::shared_lock lock(world_mtx);
        for (const auto& n : npcs) {
            if (!n.alive.load()) continue;

            char s = n.symbol();
            char& cell = grid[n.y][n.x];
            if (cell == '.') cell = s;
            else cell = '*';
        }
    }

    std::lock_guard lg(cout_mtx_ref);
    std::cout << "\n=== MAP 100x100 ('.' empty, '*' collision) ===\n";
    for (int y = 0; y < MAP_H; ++y) {
        std::cout << grid[y] << "\n";
    }
}

void World::print_survivors() {
    std::lock_guard lg(cout_mtx_ref);
    std::cout << "\n=== SURVIVORS ===\n";
    std::shared_lock lock(world_mtx);
    for (const auto& n : npcs) {
        if (n.alive.load()) {
            std::cout << type_name(n.type) << " " << n.name
                      << " (" << n.x << "," << n.y << ")\n";
        }
    }
}
