#pragma once
#include <iostream>
#include "../parsing/request-parse.hpp"

class response{
private :
    HttpRequest req;

    //post 
    std::string handelPost();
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


void handelPost(){
    if(hasCGI())
        executeCGI();
    else
        saveToFile();
}



std::string response::makeResponse(){
    if(req.methode == "Post")
        handelPost();
    // if(req.methode == "Get")
    //     handelGet();
    // if(req.methode == Delet)
    //     hendelDelet();
}

