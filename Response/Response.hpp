#pragma once
#include <iostream>
#include "../parsing/request-parse.hpp"
#include "../parsing/LocationConfig.hpp"

class response{
private :
    HttpRequest req;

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


void handelPost(){
    if(hasCGI())
        executeCGI();
    else
        saveToFile();
}

std::string response::handlePOST(){
    if(!LocationConfig::allowed_methods().find("POST"))
        return error(405);
    
    
}

std::string response::makeResponse(){
    if(req.methode == "Post")
        handlePOST();
    // if(req.methode == "Get")
    //     handelGet();
    // if(req.methode == Delet)
    //     hendelDelet();
}

