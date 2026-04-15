#include "server.hpp"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <vector>

Server::Server(int port, CommandHandler commandHandler)
    : m_port(port), m_server_fd(-1), m_commandHandler(commandHandler) {}

void Server::setup() {
    m_server_fd = socket(AF_INET, SOCK_STREAM, 0);

    int reuse = 1;
    setsockopt(m_server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(m_port);

    bind(m_server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(m_server_fd, 5);
}

// void Server::handleClient(int client_fd) {
//     char buffer[1024];

//     while (true) {
//         memset(buffer, 0, sizeof(buffer));

//         int bytes = read(client_fd, buffer, sizeof(buffer));
//         if (bytes <= 0) break;

//         std::string request(buffer, bytes);
//         std::string response = m_commandHandler.handle(request);

//         write(client_fd, response.c_str(), response.size());
//     }

//     close(client_fd);
// }

void Server::handleClient(int client_fd) {
    char buffer[1024];
    std::string accumulated;

    while (true) {
        int bytes = read(client_fd, buffer, sizeof(buffer));
        if (bytes <= 0) break;

        accumulated.append(buffer, bytes);

        while (true) {
            size_t pos = accumulated.find("\r\n");

            if (pos == std::string::npos)
                break; // incomplete command

            std::string one_command = accumulated.substr(0, pos);
            accumulated.erase(0, pos + 2);
            auto tokens = tokenize(one_command);

            std::string response = m_commandHandler.handle(tokens);

            write(client_fd, response.c_str(), response.size());
        }
    }

    close(client_fd);
}


void Server::acceptLoop() {
    while (true) {
        sockaddr_in client{};
        socklen_t len = sizeof(client);

        int client_fd = accept(m_server_fd, (sockaddr*)&client, &len);

        std::cout << "Client connected\n";

        handleClient(client_fd);

        // 🔥 future:
        // std::thread(&Server::handleClient, this, client_fd).detach();
    }
}

void Server::start() {
    setup();
    std::cout << "Server started on port " << m_port << "\n";
    acceptLoop();
}

std::vector<std::string> tokenize(const std::string& input) {
    std::istringstream iss(input);
    std::vector<std::string> tokens;
    std::string word;

    while (iss >> word) {
        tokens.push_back(word);
    }

    return tokens;
}