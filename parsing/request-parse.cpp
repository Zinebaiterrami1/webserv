# include "request-parse.hpp"

int HttpRequestParser::Request_Parser(std::string line)
{
    if(line.empty())
        std::runtime_error("No Request Is Provided!");
    if(line != "GET" || line != "POST" || line != "DELETE")
    {
        std::runtime_error("No Request Is Provided!");
    }
}