#include "Observers.h"
#include <iostream>
#include <fstream>

void ConsoleObserver::on_kill(const std::string& killer, const std::string& victim) {
    std::lock_guard lg(cout_mtx_);
    std::cout << killer << " убил " << victim << "\n";
}

void FileObserver::on_kill(const std::string& killer, const std::string& victim) {
    std::lock_guard lg(file_mtx_);
    std::ofstream f(path_, std::ios::app);
    f << killer << " убил " << victim << "\n";
}
