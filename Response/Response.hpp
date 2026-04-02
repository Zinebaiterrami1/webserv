#pragma once
#include <iostream>
#include "request-parse.hpp"
#include "LocationConfig.hpp"

class response{
private :
    HttpRequestParser request;

    //post 
    std::string handlePOST();
    std::string saveToFile();
    std::string executeCGI();
    //Get
    //Delet

public :
    response();
    response(const response &other);
    ~response();

    std::string makeResponse();
};



