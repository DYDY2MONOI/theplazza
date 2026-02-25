/*
** EPITECH PROJECT, 2025
** parser
** File description:
** plazza
*/

#pragma once
#include "Pizza.hpp"
#include <vector>
#include <string>

class Parser {
    public:
        static std::vector<Pizza> parseCommand(const std::string& input);
};
