#include <iostream>
#include <fstream>
#include <string>
#include "parsing/ConfigParser.hpp"

bool hasConfExtension(const std::string &filename)
{
    if (filename.length() < 5)
        return false;
    return filename.substr(filename.length() - 5) == ".conf";
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Usage: ./webserv <config_file.conf>" << std::endl;
        return 1;
    }

    try
    {
        ConfigParser parser(argv[1]);
        std::vector<ServerConfig> servers = parser.parse();

        std::cout << "Nombre de serveurs chargés: "
                  << servers.size() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
