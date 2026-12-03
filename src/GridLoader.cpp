#include "GridLoader.h"

#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>

#include "CellState.h"

namespace
{
std::unique_ptr<CellState> stateForCode(int code)
{
    switch (code)
    {
    case 0:
        return std::make_unique<DeadState>();
    case 1:
        return std::make_unique<AliveState>();
    case 2:
        return std::make_unique<ObstacleState>(true);
    case 3:
        return std::make_unique<ObstacleState>(false);
    default:
        throw std::invalid_argument("invalid cell state code: " + std::to_string(code));
    }
}
}

Grid GridLoader::load(const std::filesystem::path& path)
{
    std::ifstream input(path);
    if (!input)
    {
        throw std::runtime_error("cannot open input file: " + path.string());
    }
    return load(input);
}

Grid GridLoader::load(std::istream& input)
{
    int rows = 0;
    int cols = 0;
    if (!(input >> rows >> cols))
    {
        throw std::runtime_error("missing grid dimensions");
    }
    if (rows <= 0 || cols <= 0)
    {
        throw std::runtime_error("grid dimensions must be positive");
    }

    Grid grid(rows, cols);
    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < cols; ++col)
        {
            int code = -1;
            if (!(input >> code))
            {
                throw std::runtime_error("missing cell value at row " + std::to_string(row + 1) +
                                         ", column " + std::to_string(col + 1));
            }
            grid.setCell(row, col, stateForCode(code));
        }
    }
    return grid;
}
