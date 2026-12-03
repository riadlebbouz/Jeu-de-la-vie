#ifndef GRID_H
#define GRID_H
#include <memory>
#include <vector>
#include "Cell.h"
#include "CellState.h"
#include "Neighborhood.h"

class Rule;

class Grid {
public:
    Grid(int rows, int cols);
    Grid(int rows, int cols, std::unique_ptr<Neighborhood> neighborhood);
    Grid(const Grid& other);
    Grid& operator=(const Grid& other);
    Grid(Grid&&) = default;
    Grid& operator=(Grid&&) = default;

    int getRows() const;
    int getCols() const;

    bool isAlive(int r, int c) const;
    bool isFixed(int r, int c) const;
    void setCell(int r, int c, std::unique_ptr<CellState> state);
    void setNeighborhood(std::unique_ptr<Neighborhood> nbh);

    int countAliveNeighbors(int r, int c) const;

    Grid nextGeneration(const Rule& rule) const;

    bool operator==(const Grid& other) const;
    bool operator!=(const Grid& other) const;

private:
    int rows;
    int cols;
    std::vector<Cell> cells;                     
    std::unique_ptr<Neighborhood> neighborhood;
    int index(int r, int c) const;
};

#endif