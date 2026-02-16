#ifndef SERVERCONFIG_HPP
#define SERVERCONFIG_HPP
#include <iostream>
#include <vector>
#include "LocationConfig.hpp"
#include <map>
class ServerConfig
{

public:
   int port;
   std::string server_name;
   std::string root;
   std::string index;
   size_t client_max_body_size;

   std::map<int, std::string> error_pages;
   std::vector<LocationConfig> locations;
};


#endif