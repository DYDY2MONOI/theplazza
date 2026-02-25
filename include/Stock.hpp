/*
** EPITECH PROJECT, 2025
** stock
** File description:
** plazza
*/

#pragma once
#include "Pizza.hpp"
#include <ostream>
#include <iostream>
#include <mutex>
#include <map>
#include <mutex>

class Stock {
public:
    Stock();
    void refill();
    bool useIngredientsFor(const Pizza& pizza);
    std::string getStockStatus() const;
    void print() const;

private:
    std::map<std::string, int> _ingredients;
    mutable std::mutex _mutex;
};
