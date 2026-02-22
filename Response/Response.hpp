#pragma once
#include <iostream>
// #include "request.hpp"

class response{
private :
    // request req;

    //post 
    std::string Post((const Request& request);
    std::string saveToFile((const Request& request);
    std::string executeCGI((const Request& request);

public :
    std::string makeResponse();
};