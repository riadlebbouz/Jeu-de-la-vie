#include "GridWriter.h"

#include <fstream>
#include <stdexcept>

void GridWriter::write(const Grid& grid, const std::filesystem::path& path)
{
    std::ofstream output(path);
    if (!output)
    {
        throw std::runtime_error("cannot write output file: " + path.string());
    }
    write(grid, output);
}

void GridWriter::write(const Grid& grid, std::ostream& output)
{
    output << grid.getRows() << ' ' << grid.getCols() << '\n';
    for (int row = 0; row < grid.getRows(); ++row)
    {
        for (int col = 0; col < grid.getCols(); ++col)
        {
            if (col > 0)
            {
                output << ' ';
            }
            const bool alive = grid.isAlive(row, col);
            if (grid.isFixed(row, col))
            {
                output << (alive ? 2 : 3);
            }
            else
            {
                output << (alive ? 1 : 0);
            }
        }
        output << '\n';
    }
}
