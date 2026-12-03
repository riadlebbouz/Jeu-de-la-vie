#ifndef GRID_LOADER_HPP
#define GRID_LOADER_HPP

#include <filesystem>
#include <iosfwd>

#include "Grid.hpp"

class GridLoader
{
public:
    static Grid load(const std::filesystem::path& path);
    static Grid load(std::istream& input);
};

#endif
