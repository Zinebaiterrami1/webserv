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

    std::string line;

    while (std::getline(file, line))
    {
        // Supprimer espaces début/fin
        size_t start = line.find_first_not_of(" \t");
        size_t end = line.find_last_not_of(" \t");

        if (start != std::string::npos && end != std::string::npos)
            line = line.substr(start, end - start + 1);

        // Ignorer lignes vides ou commentaires
        if (line.empty() || line[0] == '#')
            continue;

        std::cout << "Ligne lue: " << line << std::endl;
    }

    file.close();

    return 0;
}
