/*
** EPITECH PROJECT, 2025
** parser
** File description:
** plazza
*/

#include "../include/Parser.hpp"
#include <regex>
#include <sstream>
#include <stdexcept>
#include <algorithm>

static PizzaType stringToPizzaType(const std::string& str) {
    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if (lower == "regina") return PizzaType::Regina;
    if (lower == "margarita") return PizzaType::Margarita;
    if (lower == "americana") return PizzaType::Americana;
    if (lower == "fantasia") return PizzaType::Fantasia;
    throw std::invalid_argument("Invalid pizza type: " + str);
}

static PizzaSize stringToPizzaSize(const std::string& str) {
    if (str == "S") return PizzaSize::S;
    if (str == "M") return PizzaSize::M;
    if (str == "L") return PizzaSize::L;
    if (str == "XL") return PizzaSize::XL;
    if (str == "XXL") return PizzaSize::XXL;
    throw std::invalid_argument("Invalid pizza size: " + str);
}

std::vector<Pizza> Parser::parseCommand(const std::string& input) {
    std::vector<Pizza> pizzas;
    std::regex orderRegex(R"(([a-zA-Z]+)\s+(S|M|L|XL|XXL)\s+x([1-9][0-9]*))");
    auto begin = std::sregex_iterator(input.begin(), input.end(), orderRegex);
    auto end = std::sregex_iterator();

    for (auto it = begin; it != end; ++it) {
        std::smatch match = *it;
        PizzaType type = stringToPizzaType(match[1].str());
        PizzaSize size = stringToPizzaSize(match[2].str());
        int count = std::stoi(match[3].str());

        for (int i = 0; i < count; ++i)
            pizzas.push_back(Pizza(type, size));
    }

    if (pizzas.empty())
        throw std::invalid_argument("Invalid order format.");

    return pizzas;
}
