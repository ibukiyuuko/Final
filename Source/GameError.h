#pragma once
#include <stdexcept>

class GameError : public std::runtime_error {
public:
    GameError(const std::string& message) : std::runtime_error(message) {};

};

class WindowError : public std::runtime_error {
public:
    WindowError(const std::string& message) : std::runtime_error(message) {};

};

class ResourceError : public std::runtime_error {
public:
    ResourceError(const std::string& message) : std::runtime_error(message) {};

};

