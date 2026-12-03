#ifndef GRID_WRITER_H
#define GRID_WRITER_H

#include <filesystem>
#include <iosfwd>

#include "Grid.h"

class GridWriter
{
public:
    static void write(const Grid& grid, const std::filesystem::path& path);
    static void write(const Grid& grid, std::ostream& output);
};

#endif
