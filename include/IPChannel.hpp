/*
** EPITECH PROJECT, 2025
** IPChanel
** File description:
** plazza
*/

#pragma once
#include <string>

class IPChannel {
public:
    IPChannel(const std::string& name, bool create);
    ~IPChannel();
    std::string requestStatus();
    void send(const std::string& msg);
    std::string receive();
    int getPizzaCount() const;
    void addPizzas(int count);
    void removePizza();

private:
    std::string _fifoPath;
    int _fd;
    int _pizzaCount = 0;
};

