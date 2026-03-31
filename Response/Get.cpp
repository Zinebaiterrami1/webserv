#include "Response.hpp"
std::string getStatusMessage(int code){
    switch(code){
        case 404: return "Not Found";
        default return "Internal Server Error";
    }
}

std::string error(int code){
    return "HTTP/1.1 " + std::to_string(code) + " " + getStatusMessage(code) + "\r\nContent-Length: 0\r\n\r\n";
}


