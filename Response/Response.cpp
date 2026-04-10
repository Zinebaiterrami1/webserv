#include "Response.hpp"

// std::string error(int code) {
//     switch (code) {
//         case 400: return "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
//         case 403: return "HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\n\r\n";
//         case 404: return "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
//         case 405: return "HTTP/1.1 405 Method Not Allowed\r\nContent-Length: 0\r\n\r\n";
//         case 500: return "HTTP/1.1 500 Internal Server Error\r\nContent-Length: 0\r\n\r\n";
//         case 501: return "HTTP/1.1 501 Not Implemented\r\nContent-Length: 0\r\n\r\n";
//         default:  return "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
//     }
// }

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
    // else if (method == "DELETE")
    //     return handleDelete();
    if (method == "POST")
        return handlePOST();

    return error(405);
}

