#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <sys/stat.h>
#include <algorithm> 
#include "../includes/request-parse.hpp"
#include "LocationConfig.hpp"
#include "ServerConfig.hpp"

class response {
private:
    HttpRequestParser request;
    const ServerConfig* serverConfig; //change add const
    LocationConfig locationConfig;

    std::string errorhandling();
    std::string executeCGI();
    
    std::string handlePOST();
    std::string handleGet();
    std::string handleDelete();

public:
    response() : serverConfig(NULL) {} //constractor

    void setRequest(const HttpRequestParser &reqParser);
    void setLocationConfig(const LocationConfig &loc);
    void setConfig(const ServerConfig &serverconfig); //channge
    std::string error(int code);
    LocationConfig &getLocation()const;
    HttpRequestParser &getRequest()const;
    std::string makeResponse();
};

std::string error(int code);
