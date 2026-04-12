#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <sys/stat.h>
#include <algorithm> 
#include "../includes/request-parse.hpp"
#include "LocationConfig.hpp"
#include "ServerConfig.hpp"
#include <unistd.h>   // pipe, fork, dup2, execve, read, write
#include <sys/wait.h> // waitpid
#include <sys/time.h> //gettimeofday
#include <fcntl.h>
#include <cstdlib>    // atoi

class response {
private:
    HttpRequestParser request;
    const ServerConfig* serverConfig; //change add const
    LocationConfig loc;

    std::string errorhandling();
    std::string executeCGI();
    
    std::string handlePOST();
    std::string handleGet();
    std::string handleDelete();

public:
    response();

    void setRequest(const HttpRequestParser &reqParser);
    void setLocationConfig(const LocationConfig &loc);
    void setConfig(const ServerConfig &serverconfig); //channge
    
    LocationConfig getLocation()const;
    HttpRequestParser getRequest()const;
    std::string makeResponse();
};

std::string error(int code);
std::string getExtension(const std::string path);