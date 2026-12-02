#include "GridLoader.hpp"
#include "GridWriter.hpp"

#include <exception>
#include <sstream>
#include <string>

bool testIo()
{
    std::istringstream input("2 3\n1 0 1\n0 1 0\n");
    Grid grid = GridLoader::load(input);
    if (grid.getRows() != 2 || grid.getCols() != 3)
    {
        return false;
    }
    if (!grid.isAlive(0, 0) || grid.isAlive(0, 1) || !grid.isAlive(0, 2))
    {
        return false;
    }

    std::ostringstream output;
    GridWriter::write(grid, output);
    if (output.str() != "2 3\n1 0 1\n0 1 0\n")
    {
        return false;
    }

    bool missingValue = false;
    try
    {
        std::istringstream bad("2 2\n1 0\n1\n");
        GridLoader::load(bad);
    }
    catch (const std::exception&)
    {
        missingValue = true;
    }
    if (!missingValue)
    {
        return false;
    }

    bool invalidCode = false;
    try
    {
        std::istringstream bad("2 2\n1 0\n0 9\n");
        GridLoader::load(bad);
    }
    catch (const std::exception&)
    {
        invalidCode = true;
    }
    return invalidCode;
}
