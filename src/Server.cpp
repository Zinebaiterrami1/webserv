# include "../includes/Server.hpp"

#define MAX_EVENTS 50

Server::Server() : data()
{
    
}

void Server::initSockets()
{
    _server_fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0); //serverSocket
    if(_server_fd == -1)
    {
        std::cerr << "Socket creation failed " << std::endl;
        exit(EXIT_FAILURE);
    }
    int opt = 1;
    if(setsockopt(_server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)\
    {
        perror("setsockopt failed");
        close(_server_fd);
        exit(EXIT_FAILURE);
    }
    memset(&_address, 0, sizeof(_address));
    _address.sin_family = AF_INET;
    _address.sin_port = htons(data.port);
    _address.sin_addr.s_addr = INADDR_ANY;

    if(bind(_server_fd, (struct sockaddr*)&_address, sizeof(_address)) < 0)
    {
        perror("bind()");
        close(_server_fd);
        exit(EXIT_FAILURE);
    }

    if(listen(_server_fd, SOMAXCONN) < 0)
    {
        perror("listen()");
        close(_server_fd);
        exit(EXIT_FAILURE);
    }

    _epoll_fd = epoll_create1(0);
    if(_epoll_fd == -1)
    {
        perror("epoll_create1()");
        close(_server_fd);
        exit(EXIT_FAILURE);
    }

    struct epoll_event ev;
    ev.events = EPOLLIN; //Ready to read
    ev.data.fd = _server_fd; //Attach FD for identification
    if(epoll_ctl(_epoll_fd, EPOLL_CTL_ADD, _server_fd, &ev) == -1)
    {
        perror("epoll_ctl()");
        close(_server_fd);
        close(_epoll_fd);
        exit(EXIT_FAILURE);
    }
    std::cout << "Server listening on port 8080" << std::endl;
}

void Server::runSockets()
{
    struct epoll_event events[MAX_EVENTS];
    while(true)
    {
        int nfds = epoll_wait(_epoll_fd, events, MAX_EVENTS, -1);
        if (nfds == -1)
        {
            if (errno == EINTR)
                continue; // Interrupted by signal
            perror("epoll_wait()");
            break;
        }

        for(int i = 0; i < nfds; i++)
        {
            if(events[i].data.fd == _server_fd)
            {
                acceptClient(_server_fd);
            }
            else
            {
                handleClient(events[i].data.fd);
            }
        }
    }
}

/*
Call accept() when server_fd is ready

Set the new client socket to non-blocking using fcntl()

Add the client fd to epoll with EPOLLIN flag

Store client info (create a Connection struct with fd and buffer)
*/
void Server::acceptClient(int server_fd)
{
    struct sockaddr_in client_add;
    socklen_t client_len = sizeof(client_add);

    _client_fd = accept(_server_fd, (struct sockaddr *)&client_add, &client_len);
    int flags = fcntl(server_fd, F_GETFL, 0);
    if(flags == -1)
    {
        perror("fcntl F_GETFL");
        return ;
    }
    // Set the O_NONBLOCK flag
    if (fcntl(server_fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl F_SETFL O_NONBLOCK");
        return ;
    }
    
    struct epoll_event ev;
    ev.events = EPOLLIN | EPOLLRDHUP; //EPOLLRDHUP detects client disconnection
    ev.data.fd = _client_fd; //Attach FD for identification
    if(epoll_ctl(_epoll_fd, EPOLL_CTL_ADD, _client_fd, &ev) == -1)
    {
        perror("epoll_ctl()");
        close(_client_fd);
        close(_epoll_fd);
        return ;
    }
    //store client info
    connections [_client_fd] = Connection(_client_fd);
    std::cout << "New client connection detected fd : " << _client_fd << std::endl;
}

/**
 * Implement handleClient()

    Call recv() to read data

    Handle return values:

    0: Data received, append to client's buffer

    = 0: Client disconnected, remove client

    < 0: Error, remove client if fatal

    Check if you have a complete HTTP request (look for "\r\n\r\n")

 */
void Server::handleClient(int fd)
{
    std::vector<char> buffer(1024); // Allocate a buffer of 1024 bytes
    size_t byte_received = recv(_client_fd, buffer.data(), buffer.size(), 0);

    if(byte_received == -1)
    {
        //Handle error (check errno)
        perror("recv failed");
        return ;
    }
    else if(byte_received == 0)
    {
        //connection closed by peer
        std::cout << "connection closed" << std::endl;
    }
    else
    {
        //Process the receiving data
        //    // Resize the vector to the actual number of bytes received for convenience
        buffer.resize(byte_received);
        std::cout << "Received " << byte_received << "bytes: " << std::string(buffer.begin(), buffer.end()) << std::endl;
    }
}

