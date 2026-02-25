/*
** EPITECH PROJECT, 2025
** reception
** File description:
** plazza
*/

#pragma once
#include "IPChannel.hpp"
#include "Pizza.hpp"
#include <vector>
#include <chrono>

class Reception {
public:
    Reception(float multiplier, int cooksPerKitchen, int refillTimeMs);
    ~Reception();
    void run();
    void createKitchen(int id);
    void dispatchPizza(const Pizza& pizza);
    void displayStatus();
    void cleanupClosedKitchens();

private:
    std::vector<IPChannel*> _kitchens;
    float _cookingMultiplier;
    int _cooksPerKitchen;
    int _refillTimeMs;
    std::vector<pid_t> _kitchenPids;
};