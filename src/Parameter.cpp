/*
** EPITECH PROJECT, 2025
** parameter
** File description:
** handle binary argument
*/

#include "../include/Parameter.hpp"
#include <stdexcept>
#include <cstdlib>

Parameters::Parameters(int argc, char** argv) {
    parseArguments(argc, argv);
}

void Parameters::parseArguments(int argc, char** argv) {
    if (argc != 4)
        throw std::invalid_argument("Usage: ./plazza <multiplier> <cooks> <refill_ms>");

    _cookingMultiplier = std::stof(argv[1]);
    _cooksPerKitchen = std::stoi(argv[2]);
    _refillTimeMs = std::stoi(argv[3]);

    if (_cookingMultiplier <= 0 || _cooksPerKitchen <= 0 || _refillTimeMs <= 0)
        throw std::invalid_argument("All parameters must be > 0");
}

float Parameters::getCookingMultiplier() const {
    return _cookingMultiplier;
}

int Parameters::getCooksPerKitchen() const {
    return _cooksPerKitchen;
}

int Parameters::getRefillTimeMs() const {
    return _refillTimeMs;
}
