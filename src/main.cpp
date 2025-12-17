#include "World.h"
#include <chrono>
#include <thread>
#include <mutex>

int main() {
    std::mutex cout_mtx;

    World world(cout_mtx);
    world.init_random(50);
    world.start();

    auto start = std::chrono::steady_clock::now();
    while (std::chrono::steady_clock::now() - start < std::chrono::seconds(30)) {
        world.print_map();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    world.stop();
    world.join();
    world.print_survivors();
    return 0;
}
