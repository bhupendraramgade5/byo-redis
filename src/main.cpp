#include "server.hpp"
#include "storage.hpp"

int main() {
    Storage storage;
    CommandHandler handler(storage);

    Server server(6379, handler);
    server.start();

    return 0;
}