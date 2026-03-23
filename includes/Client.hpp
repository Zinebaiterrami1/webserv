# pragma once

# include "../includes/Server.hpp"
# include <fstream>
# include <sstream>

struct Connection;

class Client
{
    public:
        std::string generateResponse(Connection &conn);
};