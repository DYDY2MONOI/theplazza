/*
** EPITECH PROJECT, 2025
** reception
** File description:
** plazza
*/

#include "../include/Reception.hpp"
#include "../include/Parser.hpp"
#include "../include/IPChannel.hpp"
#include "../include/Kitchen.hpp"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sstream>
#include <thread>
#include <signal.h>
#include <chrono>
#include <cerrno>
#include <cstring>

Reception::Reception(float multiplier, int cooksPerKitchen, int refillTimeMs)
    : _cookingMultiplier(multiplier), _cooksPerKitchen(cooksPerKitchen), _refillTimeMs(refillTimeMs)
{
    signal(SIGPIPE, SIG_IGN);
    signal(SIGCHLD, SIG_IGN);
}

Reception::~Reception() {
    for (pid_t pid : _kitchenPids) {
        kill(pid, SIGTERM);
        waitpid(pid, nullptr, 0);
    }
    
    for (auto* kitchen : _kitchens) {
        delete kitchen;
    }
}

void Reception::run()
{
    std::string line;
    auto lastCleanup = std::chrono::steady_clock::now();
    
    while (true) {
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::seconds>(now - lastCleanup).count() >= 1) {
            cleanupClosedKitchens();
            lastCleanup = now;
        }
        
        std::cout << "> ";
        std::cout.flush();
        
        if (!std::getline(std::cin, line))
            break;

        if (line == "exit")
            break;
        if (line == "status") {
            displayStatus();
            continue;
        }
        if (line.empty()) {
            continue;
        }
        
        try {
            auto pizzas = Parser::parseCommand(line);
            for (auto& pizza : pizzas) {
                dispatchPizza(pizza);
            }
        } catch (const std::exception& e) {
            std::cerr << "[ERROR] " << e.what() << std::endl;
        }
    }
}

void Reception::displayStatus() {
    cleanupClosedKitchens();
    
    std::cout << "=== KITCHEN STATUS ===" << std::endl;

    for (size_t i = 0; i < _kitchens.size(); ++i) {
        std::cout << "Kitchen " << i << ":" << std::endl;
        std::cout << "  Pizzas assigned: " << _kitchens[i]->getPizzaCount() << std::endl;

        try {
            std::string kitchenStatus = _kitchens[i]->requestStatus();
            std::cout << "  " << kitchenStatus;
        } catch (const std::exception& e) {
            std::cout << "  [ERROR] Cannot get status: " << e.what() << std::endl;
        }
    }

    std::cout << "Total kitchens: " << _kitchens.size() << std::endl;
    std::cout << "======================" << std::endl;
}

void Reception::createKitchen(int id)
{
    std::string fifoName = "kitchen_" + std::to_string(id);
    std::string fifoPath = "/tmp/" + fifoName;
    
    unlink(fifoPath.c_str());
    
    if (mkfifo(fifoPath.c_str(), 0666) == -1 && errno != EEXIST) {
        std::cerr << "[ERROR] Failed to create FIFO: " << strerror(errno) << std::endl;
        return;
    }

    pid_t pid = fork();
    if (pid < 0) {
        std::cerr << "[ERROR] Failed to fork kitchen" << std::endl;
        unlink(fifoPath.c_str());
        return;
    }
    
    if (pid == 0) {
        try {
            IPChannel input(fifoName, false);
            KitchenManager kitchen(_cooksPerKitchen, _cookingMultiplier, _refillTimeMs);

            std::thread kitchenThread(&KitchenManager::run, &kitchen);
            std::string buffer;
            
            while (kitchen.isRunning()) {
                try {
                    std::string msg = input.receive();
                    if (msg.empty()) {
                        std::this_thread::sleep_for(std::chrono::milliseconds(100));
                        continue;
                    }

                    buffer += msg;
                    size_t pos;
                    while ((pos = buffer.find('\n')) != std::string::npos) {
                        std::string line = buffer.substr(0, pos);
                        buffer.erase(0, pos + 1);

                        if (line.find("STATUS") != std::string::npos) {
                            std::string status = kitchen.getStatus();
                            input.send(status);
                        } else if (line.find("PING") != std::string::npos) {
                            input.send("PONG\n");
                        } else if (line.find("PIZZA") != std::string::npos) {
                            std::istringstream iss(line);
                            std::string cmd;
                            int type, size;
                            if (iss >> cmd >> type >> size) {
                                Pizza pizza(static_cast<PizzaType>(type), static_cast<PizzaSize>(size));
                                kitchen.addPizza(pizza);
                            }
                        }
                    }
                } catch (const std::exception& e) {
                    break;
                }
            }

            kitchenThread.join();
        } catch (const std::exception& e) {
            std::cerr << "[KITCHEN] Failed to initialize: " << e.what() << std::endl;
        }
        exit(0);
    }

    _kitchenPids.push_back(pid);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    try {
        IPChannel* out = new IPChannel(fifoName, true);
        _kitchens.push_back(out);
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] Failed to create kitchen communication: " << e.what() << std::endl;
        kill(pid, SIGTERM);
        _kitchenPids.pop_back();
        unlink(fifoPath.c_str());
    }
}

void Reception::dispatchPizza(const Pizza& pizza)
{
    const int maxPerKitchen = 2 * _cooksPerKitchen;

    cleanupClosedKitchens();

    for (size_t i = 0; i < _kitchens.size(); ++i) {
        auto* kitchen = _kitchens[i];
        if (kitchen->getPizzaCount() < maxPerKitchen) {
            try {
                kitchen->send("PIZZA " + std::to_string(static_cast<int>(pizza.getType())) +
                              " " + std::to_string(static_cast<int>(pizza.getSize())) + "\n");
                kitchen->addPizzas(1);
                return;
            } catch (const std::exception& e) {
                delete kitchen;
                _kitchens.erase(_kitchens.begin() + i);
                if (i < _kitchenPids.size()) {
                    _kitchenPids.erase(_kitchenPids.begin() + i);
                }
                --i;
            }
        }
    }

    createKitchen(_kitchens.size());
    
    if (!_kitchens.empty()) {
        try {
            _kitchens.back()->send("PIZZA " + std::to_string(static_cast<int>(pizza.getType())) +
                                   " " + std::to_string(static_cast<int>(pizza.getSize())) + "\n");
            _kitchens.back()->addPizzas(1);
        } catch (const std::exception& e) {
            std::cerr << "[ERROR] Failed to dispatch pizza to new kitchen: " << e.what() << std::endl;
        }
    } else {
        std::cerr << "[ERROR] Failed to create kitchen for pizza dispatch" << std::endl;
    }
}

void Reception::cleanupClosedKitchens() {
    for (size_t i = 0; i < _kitchens.size(); ++i) {
        if (i >= _kitchenPids.size()) {
            delete _kitchens[i];
            _kitchens.erase(_kitchens.begin() + i);
            --i;
            continue;
        }
        
        pid_t pid = _kitchenPids[i];
        int status;
        
        if (waitpid(pid, &status, WNOHANG) > 0) {
            delete _kitchens[i];
            _kitchens.erase(_kitchens.begin() + i);
            _kitchenPids.erase(_kitchenPids.begin() + i);
            --i;
            continue;
        }
        
        try {
            _kitchens[i]->send("PING\n");
        } catch (const std::exception& e) {
            delete _kitchens[i];
            _kitchens.erase(_kitchens.begin() + i);
            _kitchenPids.erase(_kitchenPids.begin() + i);
            --i;
        }
    }
}