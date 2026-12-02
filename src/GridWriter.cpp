#include "GridWriter.hpp"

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
    for (std::size_t row = 0; row < grid.getRows(); ++row)
    {
        for (std::size_t col = 0; col < grid.getCols(); ++col)
        {
            if (col > 0)
            {
                output << ' ';
            }
            output << grid.at(row, col).state().code();
        }
        output << '\n';
    }
}
