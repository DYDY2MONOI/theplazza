/*
** EPITECH PROJECT, 2025
** kitchen
** File description:
** plazza
*/

#pragma once
#include "Pizza.hpp"
#include "Stock.hpp"
#include <queue>
#include <thread>
#include <vector>
#include <mutex>
#include <condition_variable>

class KitchenManager {
public:
    KitchenManager(int cooks, float multiplier, int refillTimeMs);
    void run();
    std::string getStatus() const;
    void addPizza(const Pizza& pizza);
    bool isRunning() const;

private:
    void cookLoop();
    void monitorLoop();
    void refillLoop();

    std::queue<Pizza> _pizzaQueue;
    std::vector<std::thread> _cookThreads;
    mutable std::mutex _mutex;
    std::condition_variable _cv;

    int _activeCooks = 0;
    Stock _stock;
    int _cookCount;
    float _multiplier;
    int _refillTimeMs;
    bool _running;
    time_t _lastWorkTime;
};

Pizza parsePizzaCommand(const std::string& msg);
