# include "../includes/Server.hpp"

Server::Server() : _listen_fds(0), _pfds(0)
{

};

Server::~Server()
{
    // Close all client sockets
    for(int i = 0; i < _listen_fds.size(); i++)
    {
        if(_listen_fds[i] > 0)
        {
            close(_listen_fds[i]);
        }
    }
}

void Server::initSockets()
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if(fd < 0)
        throw std::runtime_error("Socket Error");
    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&_address, 0, sizeof(_address));
    //Defining Server Address
    _address.sin_family = AF_INET;
    _address.sin_port = htons(8080);
    _address.sin_addr.s_addr = INADDR_ANY;

    //Bind Socket to Address ---- fd => serverSocket
    if(bind(fd, (struct sockaddr*)&_address, sizeof(_address)) < 0)
    {
        throw std::runtime_error("Bind Error");
    }
    //Listen for Incoming Connections
    if(listen(fd, SOMAXCONN) < 0)
    {
        throw std::runtime_error("Listen Error");
    }

     _listen_fds.push_back(fd);
    pollfd p;
    p.fd = fd;
    p.events = POLLIN;
    _pfds.push_back(p);
}

void Server::runSockets()
{
    while(true)
    {
        int ret = poll(&_pfds[0], _pfds.size(), -1);
        if(ret < 0)
            throw std::runtime_error("Poll Error");
        for(int i = 0; i < _pfds.size(); i++)
        {
            if (_pfds[i].revents & POLLIN)
            {
                if (isListeningSocket(_pfds[i].fd))
                    acceptClient(_pfds[i].fd);
                else
                    handleClient(_pfds[i].fd);
            }
        }
    }
}

void Server::acceptClient(int server_fd)
{
    sockaddr_in client;
    socklen_t len = sizeof(client);

    int client_fd = accept(server_fd, (sockaddr*)& client, &len);
    if(client_fd < 0) return ;

    pollfd p;
    p.fd = client_fd;
    p.events = POLLIN;
    _pfds.push_back(p);

    connections[client_fd] = Connection(client_fd);
}

void Server::handleClient(int fd)
{
    char buf[4096];
    int bytes = recv(fd, buf, sizeof(buf), 0);

    if (bytes <= 0)
    {
        close(fd);
        removeFd(fd);
        return;
    }

    connections[fd].buffer.append(buf, bytes);

    if (parser.parse(connections[fd]))
        processRequest(fd);
}