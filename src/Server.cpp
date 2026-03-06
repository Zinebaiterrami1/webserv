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
    _address.sin_port = htons(8080); //Port>?????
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
    ev.events = EPOLLIN; //REady to read
    ev.data.fd = _server_fd; //Attach FD for idenrificaion
    if(epoll_ctl(_epoll_fd, EPOLL_CTL_ADD, _server_fd, &ev) == -1)
    {
        perror("epoll_ctl()");
        close(_server_fd);
        close(_epoll_fd);
        exit(EXIT_FAILURE);
    }
    struct epoll_event events[MAX_EVENTS];
    while(true)
    {
        int nfds = epoll_wait(_epoll_fd, events, MAX_EVENTS, -1);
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

