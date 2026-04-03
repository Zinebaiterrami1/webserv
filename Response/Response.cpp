#include "Response.hpp"


std::string response::makeResponse(){
    if(request.method == "POST")
       return handlePOST();
    else if(request.method == "GET")
        return handleGet();
    // if(req.methode == Delet)
    //     hendelDelet();
    return "";
}

response& response::operator=(const response& other)
{
    if(this != &other)
    {
        request = other.request;
        serverConfig = other.serverConfig;
        locationConfig = other.locationConfig;
    }
    return *this;
}