#include "ConfigParser.hpp"
#include "ServerConfig.hpp"
#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include <iostream>

ConfigParser::ConfigParser()
{

}

static std::string trim(const std::string &s)
{
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == std::string::npos)
        return "";
    // std::cout << s<< std::endl;
    return s.substr(start, end - start + 1);
}

ConfigParser::ConfigParser(const std::string &filename)
{
    _filename = filename;
}

std::vector<ServerConfig> ConfigParser::parse()
{
    std::ifstream file(_filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("Cannot open config file");

    std::string line;

    while (std::getline(file, line))
    {
        line = trim(line);

        if (line.empty() || line[0] == '#')
            continue;

        if (line == "server")
        {
            if (!std::getline(file, line))
                throw std::runtime_error("Expected '{' after server");

            line = trim(line);
            if (line != "{")
                throw std::runtime_error("Expected '{' after server");

            parseServerBlock(file);
        }
        else
        {
            throw std::runtime_error("Invalid directive outside server block: " + line);
        }
    }

    return _servers;
}


void ConfigParser::parseLocationBlock(std::ifstream &file, ServerConfig &server, const std::string &firstLine)
{
    LocationConfig location;
    std::string line;

    size_t start = firstLine.find(' ');
    size_t brace = firstLine.find('{');
    if (start == std::string::npos || brace == std::string::npos)
        throw std::runtime_error("Invalid location syntax");

    location.path = trim(firstLine.substr(start, brace - start));

    while (std::getline(file, line))
    {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (line == "}") break;

        if (line[line.size() - 1] != ';')
            throw std::runtime_error("Missing ';' in location");

        line.erase(line.size() - 1);
        size_t pos = line.find(' ');
        if (pos == std::string::npos)
            throw std::runtime_error("Invalid directive in location");

        std::string key = line.substr(0, pos);
        std::string value = trim(line.substr(pos + 1));

        if (key == "allowed_methods")
        {
            std::stringstream ss(value);
            std::string method;
            while (ss >> method)
                location.allowed_methods.push_back(method);
        }
        else if (key == "autoindex")
        {
            if (value == "on") location.autoindex = true;
            else if (value == "off") location.autoindex = false;
            else throw std::runtime_error("Invalid autoindex value");
        }
        else if (key == "upload_path")
        {
            location.upload_path = value;
        }
        else if (key == "cgi_pass")
        {
                location.cgi_ext[location.path] = value;
                // std::cout << "Added CGI mapping:" << std::endl;
                // std::cout << "Extension: " << location.path << std::endl;
                // std::cout << "Interpreter: " << value << std::endl;
        }
        else
        {
            throw std::runtime_error("Unknown directive in location: " + key);
        }
    }
    server.locations.push_back(location);
}
void ConfigParser::parseServerBlock(std::ifstream &file)
{
    ServerConfig server;
    std::string line;

    bool listenSet = false;
    bool serverNameSet = false;
    bool rootSet = false;
    bool indexSet = false;

    while (std::getline(file, line))
    {
        line = trim(line);

        if (line.empty() || line[0] == '#')
            continue;

        if (line == "}")
            break;

        if (line.find("location") == 0 && line[line.size() - 1] == '{')
        {
            parseLocationBlock(file, server, line);
            continue;
        }

        if (line[line.size() - 1] != ';')
            throw std::runtime_error("Missing ';'");

        line.erase(line.size() - 1);

        size_t pos = line.find(' ');
        if (pos == std::string::npos)
            throw std::runtime_error("Invalid directive format");

        std::string key = line.substr(0, pos);
        std::string value = trim(line.substr(pos + 1));

        if (key == "listen")
        {
            if (listenSet) throw std::runtime_error("listen duplicated");
            int port = std::atoi(value.c_str());
            if (port <= 0 || port > 65535)
                throw std::runtime_error("Invalid port");
            server.port = port;
            listenSet = true;
        }
        else if (key == "server_name")
        {
            if (serverNameSet) throw std::runtime_error("server_name duplicated");
            server.server_name = value;
            serverNameSet = true;
        }
        else if (key == "root")
        {
            if (rootSet) throw std::runtime_error("root duplicated");
            server.root = value;
            rootSet = true;
        }
        else if (key == "index")
        {
            if (indexSet) throw std::runtime_error("index duplicated");
            server.index = value;
            indexSet = true;
        }
        else if (key == "client_max_body_size")
        {
            size_t len = value.size();
            if (len < 2 || value[len - 1] != 'M')
                throw std::runtime_error("Invalid client_max_body_size format");

            int size = std::atoi(value.substr(0, len - 1).c_str());
            if (size <= 0)
                throw std::runtime_error("Invalid client_max_body_size value");

            server.client_max_body_size = size * 1024 * 1024;
        }
        else if (key == "error_page")
        {
            size_t sp = value.find(' ');
            if (sp == std::string::npos)
                throw std::runtime_error("Invalid error_page");

            int code = std::atoi(value.substr(0, sp).c_str());
            std::string path = trim(value.substr(sp + 1));

            if (code < 100 || code > 599)
                throw std::runtime_error("Invalid error code");

            server.error_pages[code] = path;
        }
        else
        {
            throw std::runtime_error("Unknown directive in server: " + key);
        }
    }

    if (!listenSet)
        throw std::runtime_error("listen missing in server block");

    _servers.push_back(server);
}

