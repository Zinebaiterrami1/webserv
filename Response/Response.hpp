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
#include <unistd.h>     
#include <sys/wait.h>   
#include <stdlib.h>    


class response {
private:
    HttpRequestParser request;
    const ServerConfig* serverConfig; //change add const
    LocationConfig locationConfig;

    std::string handlePOST();
    std::string saveToFile();
    std::string executeCGI();

    std::string handleGet();
    std::string handleDelete();

public:
    response() : serverConfig(NULL) {} //constractor

    void setRequest(const HttpRequestParser &reqParser);
    void setLocationConfig(const LocationConfig &loc);
    void setConfig(const ServerConfig &serverconfig); //channge
    std::string makeResponse();

   std::string buildFullPath();
    bool isValidPath(const std::string& path);
    bool isDirectory(const std::string& path);
    std::string handleDirectory(std::string path);
    std::string readFile(const std::string& path);
    std::string getContentType(const std::string& path);
    std::string buildResponse(const std::string& body, const std::string& contentType);
    std::string executeCGI(const std::string& path, const std::string& interpreter);
};

std::string error(int code);
