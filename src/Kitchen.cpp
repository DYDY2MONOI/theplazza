/*
** EPITECH PROJECT, 2025
** kitchen
** File description:
** plazz
*/

#include "../include/Kitchen.hpp"
#include "../include/Pizza.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <sstream>

KitchenManager::KitchenManager(int cooks, float multiplier, int refillTimeMs)
    : _cookCount(cooks), _multiplier(multiplier), _refillTimeMs(refillTimeMs),
      _stock(), _running(true)
{
    _lastWorkTime = time(nullptr);
}

std::string KitchenManager::getStatus() const {
    std::lock_guard<std::mutex> lock(_mutex);

    std::string status = "Pizzas in queue: " + std::to_string(_pizzaQueue.size()) + "\n";
    status += "  Active cooks: " + std::to_string(_activeCooks) + "/" + std::to_string(_cookCount) + "\n";
    status += "  Stock: " + _stock.getStockStatus() + "\n";

    return status;
}

void KitchenManager::addPizza(const Pizza& pizza) {
    std::lock_guard<std::mutex> lock(_mutex);
    _pizzaQueue.push(pizza);
    _lastWorkTime = time(nullptr);
    _cv.notify_one();
}

void KitchenManager::run()
{
    for (int i = 0; i < _cookCount; ++i)
        _cookThreads.emplace_back(&KitchenManager::cookLoop, this);

    std::thread(&KitchenManager::monitorLoop, this).detach();
    std::thread(&KitchenManager::refillLoop, this).detach();

    while (_running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    _cv.notify_all();
    for (auto& t : _cookThreads)
        if (t.joinable()) t.join();
}

bool KitchenManager::isRunning() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _running;
}

void KitchenManager::cookLoop()
{
    while (true) {
        std::unique_lock lock(_mutex);
        _cv.wait(lock, [&] { return !_pizzaQueue.empty() || !_running; });

        if (!_running) break;

        Pizza pizza = _pizzaQueue.front();
        _pizzaQueue.pop();
        _activeCooks++;

        if (!_stock.useIngredientsFor(pizza)) {
            _pizzaQueue.push(pizza);
            _activeCooks--;
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        _lastWorkTime = time(nullptr);
        lock.unlock();

        std::cout << "[COOK] Starting " << pizza.toString() << std::endl;

        auto startTime = std::chrono::steady_clock::now();

        int timeToBake = static_cast<int>(pizza.getBaseCookingTime() * _multiplier * 1000);
        std::this_thread::sleep_for(std::chrono::milliseconds(timeToBake));

        auto endTime = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        std::cout << "[COOK] Pizza " << pizza.toString() << " done in "
                  << duration.count() << "ms (" << (timeToBake/1000.0) << "s expected)!" << std::endl;

        lock.lock();
        _activeCooks--;
        _lastWorkTime = time(nullptr);
    }
}

void KitchenManager::monitorLoop() {
    while (true) {
        std::unique_lock<std::mutex> lock(_mutex);
        if (!_running) break;
        
        time_t now = time(nullptr);
        bool hasWork = !_pizzaQueue.empty() || _activeCooks > 0;
        lock.unlock();
        
        if (!hasWork && (now - _lastWorkTime > 5)) {
            std::cout << "[KITCHEN] Inactive for 5s, shutting down" << std::endl;
            std::lock_guard<std::mutex> lockGuard(_mutex);
            _running = false;
            _cv.notify_all();
            break;
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void KitchenManager::refillLoop() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::milliseconds(_refillTimeMs));
        std::lock_guard<std::mutex> lock(_mutex);
        if (!_running) break;
        _stock.refill();
    }
}

Pizza parsePizzaCommand(const std::string& msg) {
    std::istringstream iss(msg);
    std::string pizzaWord;
    int typeInt, sizeInt;
    iss >> pizzaWord >> typeInt >> sizeInt;
    return Pizza(static_cast<PizzaType>(typeInt), static_cast<PizzaSize>(sizeInt));
}