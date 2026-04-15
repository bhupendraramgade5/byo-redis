#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include <string>
#include "storage.hpp"

class CommandHandler {
private:
    Storage& storage;

public:
    CommandHandler(Storage& storage);
    std::string handle(const std::vector<std::string>& tokens);
};

#endif