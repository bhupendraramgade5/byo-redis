#ifndef SERVER_HPP
#define SERVER_HPP

#include "commands.hpp"

class Server {
private:
    int m_port;
    int m_server_fd;
    CommandHandler m_commandHandler;

    void setup();
    void acceptLoop();
    void handleClient(int client_fd);

public:
    Server(int port, CommandHandler handler);
    void start();
};

#endif