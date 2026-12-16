#include "ArtifactManager.h"

#include <fstream>
#include <iostream>
#include <string>

// Usage:
//   ./artifact_manager <input_file>   -> reads commands from the file
//   ./artifact_manager                -> reads commands from standard input
int main(int argc, char *argv[])
{
    ArtifactManager manager;
    std::string line;

    if (argc > 1)
    {
        std::ifstream input(argv[1]);
        if (!input)
        {
            std::cerr << "Error: Could not open file '" << argv[1] << "'." << std::endl;
            return 1;
        }
        while (std::getline(input, line))
            manager.parseAndExecute(line);
    }
    else
    {
        while (std::getline(std::cin, line))
            manager.parseAndExecute(line);
    }

    return 0;
}
