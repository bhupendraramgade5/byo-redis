#include "commands.hpp"
#include <sstream>
#include <vector>

CommandHandler::CommandHandler(Storage& storage) : storage(storage) {}

std::string CommandHandler::handle(const std::vector<std::string>& tokens) {
    if (tokens.empty()) {
        return "-ERR invalid request\r\n";
    }

    const std::string& cmd = tokens[0];

    if (cmd == "PING") {
        return "+PONG\r\n";
    }

    // Example: SET key value
    if (cmd == "SET") {
        if (tokens.size() < 3) {
            return "-ERR invalid SET command\r\n";
        }
        const std::string& key = tokens[1];
        const std::string& value = tokens[2];
        storage.set(key, value);
        return "+OK\r\n";
    }

    if (cmd == "GET") {
        if (tokens.size() < 2) {
            return "-ERR invalid GET command\r\n";
        }
        const std::string& key = tokens[1];
        std::string val = storage.get(key);
        if (val.empty()) return "$-1\r\n";

        return "$" + std::to_string(val.size()) + "\r\n" + val + "\r\n";
    }

    return "-ERR unknown command\r\n";
}