/*
** EPITECH PROJECT, 2025
** header
** File description:
** main
*/

#include "../include/Parameter.hpp"
#include "../include/Reception.hpp"
#include <iostream>

int main(int argc, char** argv) {
    try {
        Parameters params(argc, argv);
        
        std::cout << "Multiplier: " << params.getCookingMultiplier() << "\n";
        std::cout << "Cooks per kitchen: " << params.getCooksPerKitchen() << "\n";
        std::cout << "Refill time: " << params.getRefillTimeMs() << "ms\n";
        
        Reception reception(params.getCookingMultiplier(), 
                          params.getCooksPerKitchen(), 
                          params.getRefillTimeMs());
        reception.run();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 84;
    }
    return 0;
}
