#ifndef GRID_HPP
#define GRID_HPP

#include <cstddef>
#include <memory>
#include <vector>

#include "Cell.hpp"
#include "Neighborhood.hpp"

class Grid
{
public:
    Grid(std::size_t rows, std::size_t cols, std::unique_ptr<Neighborhood> neighborhood = nullptr);
    Grid(const Grid& other);
    Grid& operator=(const Grid& other);
    Grid(Grid&& other) noexcept = default;
    Grid& operator=(Grid&& other) noexcept = default;

    std::size_t getRows() const;
    std::size_t getCols() const;
    std::size_t rows() const;
    std::size_t cols() const;

    Cell& at(std::size_t row, std::size_t col);
    const Cell& at(std::size_t row, std::size_t col) const;

    bool isAlive(std::size_t row, std::size_t col) const;
    void setCell(std::size_t row, std::size_t col, std::unique_ptr<CellState> state);
    void setNeighborhood(std::unique_ptr<Neighborhood> neighborhood);

    int countAliveNeighbors(std::size_t row, std::size_t col) const;
    Grid nextGeneration(const Rule& rule) const;

    bool operator==(const Grid& other) const;
    bool operator!=(const Grid& other) const;

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<Cell> cells_;
    std::unique_ptr<Neighborhood> neighborhood_;
};

#endif
