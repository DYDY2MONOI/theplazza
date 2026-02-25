/*
** EPITECH PROJECT, 2025
** parameter
** File description:
** plaza
*/

#pragma once
#include <string>

class Parameters {
public:
    Parameters(int argc, char** argv);

    float getCookingMultiplier() const;
    int getCooksPerKitchen() const;
    int getRefillTimeMs() const;

private:
    float _cookingMultiplier;
    int _cooksPerKitchen;
    int _refillTimeMs;

    void parseArguments(int argc, char** argv);
};
