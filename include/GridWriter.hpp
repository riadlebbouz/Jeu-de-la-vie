#ifndef GRID_WRITER_HPP
#define GRID_WRITER_HPP

#include <filesystem>
#include <iosfwd>

#include "Grid.hpp"

class GridWriter
{
public:
    static void write(const Grid& grid, const std::filesystem::path& path);
    static void write(const Grid& grid, std::ostream& output);
};

#endif
