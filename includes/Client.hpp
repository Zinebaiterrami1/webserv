# pragma once

# include "request-parse.hpp"
# include "Server.hpp"


class Client
{
    public:
        std::string generateResponse(Connection &conn);
};