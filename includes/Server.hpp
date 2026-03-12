# pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <poll.h>
#include <sys/epoll.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>
#include "../parsing/ServerConfig.hpp"

//Struct to hold client connection data
struct Connection
{
    int fd;
    std::string buffer;
    // HttpRequest request;
    // ParseState state;

    Connection(int fd) : fd(fd) {}
};

class Server
{
    private:
        std::vector<int> _listen_fds;
        std::vector<pollfd> _pfds;
        std::map<int, Connection> connections; // Store client connections
        // Socket info
        int _server_fd;
        int _epoll_fd;
        int _client_fd;
        ServerConfig data; //to get host 127.0.0.1, 
        struct sockaddr_in _address;
    public:
        Server();
        ~Server();

        //Core fuctions
        void initSockets(); //Setup server socket
        void runSockets();  //Main event loop

        // Configuration (implement later)
        // void loadConfig(std::string& path);
        
        //Client handling
        void acceptClient(int server_fd);
        void handleClient(int fd);
        void removeClient(int fd);

        // Getters
        int getServerFd() const { return _server_fd; }
};

/*
In C++, "poll" typically refers to the poll() system call used for I/O multiplexing, 
allowing a program to efficiently monitor multiple file descriptors (like sockets, pipes, or files)
to see if they are ready for reading, writing, or if an error occurred.
*/