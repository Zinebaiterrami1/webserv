#pragma once
#include <iostream>
#include "../parsing/request-parse.hpp"
#include "../parsing/LocationConfig.hpp"

class response{
private :
    HttpRequest request;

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



