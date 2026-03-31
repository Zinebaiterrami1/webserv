#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <sys/stat.h>
#include <algorithm> // pour std::find
#include "../includes/request-parse.hpp"
#include "LocationConfig.hpp"

class response {
private:
    HttpRequest request;
    LocationConfig locationConfig;

    // POST
    std::string handlePOST();
    std::string saveToFile();
    std::string executeCGI();

    // GET
    std::string handleGet();

    // DELETE
    std::string handleDelete();

public:
    response();
    response(const response &other);
    ~response();

    void setRequest(const HttpRequest &req) { request = req; }
    void setLocationConfig(const LocationConfig &loc) { locationConfig = loc; }

    std::string makeResponse();
};

// Fonction utilitaire pour construire l'erreur HTTP
std::string error(int code);
