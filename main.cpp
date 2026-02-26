#include <iostream>
#include <fstream>
#include <string>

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

    std::string configFile = argv[1];

    if (!hasConfExtension(configFile))
    {
        std::cerr << "Error: Config file must have .conf extension" << std::endl;
        return 1;
    }

    std::ifstream file(configFile.c_str());
    if (!file.is_open())
    {
        std::cerr << "Error: Config file does not exist or cannot be opened: "
                  << configFile << std::endl;
        return 1;
    }

    std::cout << "Config file OK: " << configFile << std::endl;

    file.close();

    // 👉 ICI : appel du parser + lancement serveur
    // ServerConfig server = parseConfig(configFile);
    // startServer(server);

    return 0;
}
