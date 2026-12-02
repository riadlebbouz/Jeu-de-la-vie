#include "GridLoader.hpp"

#include <fstream>
#include <stdexcept>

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
    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!(input >> rows >> cols))
    {
        throw std::runtime_error("missing grid dimensions");
    }
    if (rows == 0 || cols == 0)
    {
        throw std::runtime_error("grid dimensions must be positive");
    }

    Grid grid(rows, cols);
    for (std::size_t row = 0; row < rows; ++row)
    {
        for (std::size_t col = 0; col < cols; ++col)
        {
            int code = -1;
            if (!(input >> code))
            {
                throw std::runtime_error("missing cell value at row " + std::to_string(row + 1) +
                                         ", column " + std::to_string(col + 1));
            }
            grid.setCell(row, col, makeCellState(code));
        }
    }
    return grid;
}
