/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Stock.cpp
*/

#include "../include/Stock.hpp"
#include <iostream>

Stock::Stock() {
    _ingredients["dough"] = 5;
    _ingredients["tomato"] = 5;
    _ingredients["gruyere"] = 5;
    _ingredients["ham"] = 5;
    _ingredients["mushrooms"] = 5;
    _ingredients["steak"] = 5;
    _ingredients["eggplant"] = 5;
    _ingredients["goat_cheese"] = 5;
    _ingredients["chief_love"] = 5;
}

std::string Stock::getStockStatus() const {
    std::lock_guard<std::mutex> lock(_mutex);
    std::string status;
    
    for (const auto& [ingredient, quantity] : _ingredients) {
        status += ingredient + ":" + std::to_string(quantity) + " ";
    }
    
    return status;
}

void Stock::refill() {
    std::lock_guard<std::mutex> lock(_mutex);
    for (auto& [ingredient, quantity] : _ingredients) {
        quantity++;
    }
}

bool Stock::useIngredientsFor(const Pizza& pizza) {
    std::lock_guard<std::mutex> lock(_mutex);

    if (_ingredients["dough"] < 1)
        return false;
    
    switch (pizza.getType()) {
        case PizzaType::Margarita:
            if (_ingredients["tomato"] < 1 || _ingredients["gruyere"] < 1)
                return false;
            break;
        case PizzaType::Regina:
            if (_ingredients["tomato"] < 1 || _ingredients["gruyere"] < 1 ||
                _ingredients["ham"] < 1 || _ingredients["mushrooms"] < 1)
                return false;
            break;
        case PizzaType::Americana:
            if (_ingredients["tomato"] < 1 || _ingredients["gruyere"] < 1 ||
                _ingredients["steak"] < 1)
                return false;
            break;
        case PizzaType::Fantasia:
            if (_ingredients["tomato"] < 1 || _ingredients["eggplant"] < 1 ||
                _ingredients["goat_cheese"] < 1 || _ingredients["chief_love"] < 1)
                return false;
            break;
        default:
            return false;
    }
    
    _ingredients["dough"]--;
    
    switch (pizza.getType()) {
        case PizzaType::Margarita:
            _ingredients["tomato"]--;
            _ingredients["gruyere"]--;
            break;
        case PizzaType::Regina:
            _ingredients["tomato"]--;
            _ingredients["gruyere"]--;
            _ingredients["ham"]--;
            _ingredients["mushrooms"]--;
            break;
        case PizzaType::Americana:
            _ingredients["tomato"]--;
            _ingredients["gruyere"]--;
            _ingredients["steak"]--;
            break;
        case PizzaType::Fantasia:
            _ingredients["tomato"]--;
            _ingredients["eggplant"]--;
            _ingredients["goat_cheese"]--;
            _ingredients["chief_love"]--;
            break;
    }
    
    return true;
}

void Stock::print() const {
    std::lock_guard<std::mutex> lock(_mutex);
    std::cout << "[STOCK] ";
    for (const auto& [ingredient, qty] : _ingredients)
        std::cout << ingredient << ":" << qty << " ";
    std::cout << std::endl;
}
