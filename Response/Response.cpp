#include "Response.hpp"

response::response() : serverConfig(NULL) {} //constractor

void response::setRequest(const HttpRequestParser &reqParser) {
    request = reqParser;
}

void response::setLocationConfig(const LocationConfig &loc) {
     this->loc = loc; 
}

void response::setConfig(const ServerConfig &config)
{
    serverConfig = &config; //new method
}

LocationConfig response::getLocation()const {
    return loc;
}

HttpRequestParser response::getRequest()const {
    return request;
}

// std::string response::handlePOST() {
//     return error(501);
// }

std::string response::makeResponse() {
    std::string method = request.getMethod();

    if (method == "GET")
        return handleGet();
    else if (method == "DELETE")
        return handleDelete();
    if (method == "POST")
        return handlePOST();
    
    return buildErrorResponse(405);
}

