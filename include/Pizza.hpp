/*
** EPITECH PROJECT, 2025
** piazza
** File description:
** plazza
*/

#pragma once
#include <string>

enum class PizzaType {
    Regina = 1,
    Margarita = 2,
    Americana = 4,
    Fantasia = 8
};

enum class PizzaSize {
    S = 1,
    M = 2,
    L = 4,
    XL = 8,
    XXL = 16
};

class Pizza {
    public:
        Pizza(PizzaType type, PizzaSize size);

        PizzaType getType() const;
        PizzaSize getSize() const;
        int getBaseCookingTime() const;
        std::string toString() const;

    private:
        PizzaType _type;
        PizzaSize _size;
};
