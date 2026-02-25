/*
** EPITECH PROJECT, 2025
** pizza
** File description:
** plazza
*/

#include "../include/Pizza.hpp"

#include <stdexcept>

Pizza::Pizza(PizzaType type, PizzaSize size)
    : _type(type), _size(size) {}

PizzaType Pizza::getType() const {
    return _type;
}

PizzaSize Pizza::getSize() const {
    return _size;
}

int Pizza::getBaseCookingTime() const {
    switch (_type) {
        case PizzaType::Margarita: return 1;
        case PizzaType::Regina: return 2;
        case PizzaType::Americana: return 2;
        case PizzaType::Fantasia: return 4;
        default: return 1;
    }
}

std::string Pizza::toString() const {
    std::string typeStr;
    switch (_type) {
        case PizzaType::Regina: typeStr = "Regina"; break;
        case PizzaType::Margarita: typeStr = "Margarita"; break;
        case PizzaType::Americana: typeStr = "Americana"; break;
        case PizzaType::Fantasia: typeStr = "Fantasia"; break;
        default: typeStr = "Unknown";
    }

    std::string sizeStr;
    switch (_size) {
        case PizzaSize::S: sizeStr = "S"; break;
        case PizzaSize::M: sizeStr = "M"; break;
        case PizzaSize::L: sizeStr = "L"; break;
        case PizzaSize::XL: sizeStr = "XL"; break;
        case PizzaSize::XXL: sizeStr = "XXL"; break;
        default: sizeStr = "?";
    }

    return typeStr + " " + sizeStr;
}
