#include <iostream>
#include <cstdlib>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char **argv)
{
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;
    // first thing for the connection is we need a way to connect to the server
    // so first we have to create  a place where the external  elements can connect in case we are creating a server
    // so first we create a file_desccripter using:: socket(. . .)
    // AF_NET :: IPv4 protocol
    // SOCK_STREAM :: TCP connection
    // 0 :: the option is not being used here

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        std::cerr << "Failed to create server socket\n";
        return 1;
    }

    // Since the tester restarts your program quite often, setting SO_REUSEADDR
    // ensures that we don't run into 'Address already in use' errors
    int reuse = 1;
    // int setsockopt(int __fd, int __level, int __optname, const void *__optval, socklen_t __optlen) noexcept(true)
    // setting socket option for the file_descriptor obtained from the socket(. . . ) fiunction
    //__fd :: server_fd
    //__level :: SOL_SOCKET ::
    //  __optname :: SO_REUSEADDR ::
    //__optval :: Flag ::
    //__optlen :: Flag_size ::
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0)
    {
        std::cerr << "setsockopt failed\n";
        return 1;
    }
    // setting up the socket  address properties for the port
    // sin_family :: IP protocol version
    // sin_addr.s_addr :: IP address that you are going to use
    //  sin_port :: Port Number that you want to use
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(6379);

    // Binding file_descriptor we obtained previously  witht the sockaddr properties (i.e binging to the port)
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) != 0)
    {
        std::cerr << "Failed to bind to port 6379\n";
        return 1;
    }

    int connection_backlog = 5;
    if (listen(server_fd, connection_backlog) != 0)
    {
        std::cerr << "listen failed\n";
        return 1;
    }

    struct sockaddr_in client_addr;
    int client_addr_len = sizeof(client_addr);
    std::cout << "Waiting for a client to connect...\n";

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    std::cout << "Logs from your program will appear here!\n";

    // Uncomment the code below to pass the first stage

    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_len);
    std::cout << "Client connected\n";
    const char *response = "+PONG\r\n";
    char buffer[1024] = {0};
    while (true)
    {
        int bytes_read = read(client_fd, buffer, sizeof(buffer));
        if (bytes_read < 0)
        {
            std::cout << "could not read the request buffer" << std::endl;
            return 1;
        }

        std ::string request(buffer);
        if (request.find("PING") != std::string::npos)
        {
            write(client_fd, response, strlen(response));
        }

        memset(buffer, 0, sizeof(buffer));
    }

    // send(client_fd ,response, strlen(response), 0);
    // close(client_fd);
    close(server_fd);

    return 0;
}
