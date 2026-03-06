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
#include "../parsing/ConfigParser.hpp"
// struct Connection
// {
//     int fd;
//     std::string buffer;
//     HttpRequest request;
//     ParseState state;

//     Connection(int fd) : fd(fd), state(READING_HEADERS) {}
// };

class Server
{
    private:
        std::vector<int> _listen_fds;
        std::vector<pollfd> _pfds;
        // std::map<int, Connection> connections;
        // Socket info
        int _server_fd;
        int _epoll_fd;
        ConfigParser data; //to get host 127.0.0.1, 
        struct sockaddr_in _address;
    public:
        Server();
        ~Server();
        void loadConfig(std::string& path);
        void initSockets();
        void runSockets();
        void acceptClient(int server_fd);
        void handleClient(int fd);
};

/*
In C++, "poll" typically refers to the poll() system call used for I/O multiplexing, 
allowing a program to efficiently monitor multiple file descriptors (like sockets, pipes, or files)
to see if they are ready for reading, writing, or if an error occurred.
*/