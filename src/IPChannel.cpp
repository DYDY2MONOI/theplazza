/*
** EPITECH PROJECT, 2025
** IPChannel
** File description:
** plazza
*/

#include "../include/IPChannel.hpp"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdexcept>
#include <cstring>
#include <errno.h>

IPChannel::IPChannel(const std::string& name, bool create)
    : _fifoPath("/tmp/" + name)
{
    int flags = create ? O_WRONLY : O_RDONLY;
    
    int attempts = 0;
    while (attempts < 10) {
        _fd = open(_fifoPath.c_str(), flags);
        if (_fd != -1) break;
        
        if (errno == ENXIO) {
            usleep(50000);
            attempts++;
            continue;
        } else {
            break;
        }
    }
    
    if (_fd == -1) {
        throw std::runtime_error("open fifo failed: " + std::string(strerror(errno)));
    }
}

IPChannel::~IPChannel() {
    if (_fd != -1) {
        close(_fd);
    }
}

std::string IPChannel::requestStatus() {
    send("STATUS\n");
    return receive();
}

void IPChannel::send(const std::string& msg) {
    if (_fd == -1) {
        throw std::runtime_error("Channel is closed");
    }
    
    ssize_t result = write(_fd, msg.c_str(), msg.size());
    if (result == -1) {
        if (errno == EPIPE || errno == EBADF) {
            throw std::runtime_error("Kitchen connection closed");
        }
        throw std::runtime_error("Failed to send message: " + std::string(strerror(errno)));
    }
}

std::string IPChannel::receive() {
    if (_fd == -1) {
        throw std::runtime_error("Channel is closed");
    }
    
    char buffer[1024] = {0};
    int bytesRead = read(_fd, buffer, sizeof(buffer) - 1);
    if (bytesRead <= 0) {
        if (bytesRead == 0 || errno == EPIPE || errno == EBADF) {
            throw std::runtime_error("Kitchen connection closed");
        }
        return "";
    }
    return std::string(buffer, bytesRead);
}

int IPChannel::getPizzaCount() const {
    return _pizzaCount;
}

void IPChannel::addPizzas(int count) {
    _pizzaCount += count;
}

void IPChannel::removePizza() {
    if (_pizzaCount > 0) _pizzaCount--;
}