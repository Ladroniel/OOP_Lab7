#pragma once
#include <string>
#include <mutex>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void on_kill(const std::string& killer, const std::string& victim) = 0;
};

class ConsoleObserver final : public Observer {
public:
    explicit ConsoleObserver(std::mutex& cout_mtx) : cout_mtx_(cout_mtx) {}
    void on_kill(const std::string& killer, const std::string& victim) override;

private:
    std::mutex& cout_mtx_;
};

class FileObserver final : public Observer {
public:
    explicit FileObserver(std::string path = "log.txt") : path_(std::move(path)) {}
    void on_kill(const std::string& killer, const std::string& victim) override;

private:
    std::string path_;
    std::mutex file_mtx_;
};
