#ifndef GRID_LOADER_H
#define GRID_LOADER_H

#include <filesystem>
#include <iosfwd>

#include "Grid.h"

class GridLoader
{
public:
    static Grid load(const std::filesystem::path& path);
    static Grid load(std::istream& input);
};

#endif
