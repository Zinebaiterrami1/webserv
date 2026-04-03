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
    ServerConfig* serverConfig;
    LocationConfig locationConfig;

    std::string handlePOST();
    std::string saveToFile();
    std::string executeCGI();

    std::string handleGet();
    std::string handleDelete();

public:
    response();
    response(const response &other);
    ~response();

    void setRequest(const HttpRequestParser &reqParser) {
        request = reqParser;
    }

    void setLocationConfig(const LocationConfig &loc) { locationConfig = loc; }

    std::string makeResponse();
};

std::string error(int code);
