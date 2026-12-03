#ifndef CELL_HPP
#define CELL_HPP

#include <memory>

#include "CellState.hpp"
#include "Rule.hpp"

class Cell
{
public:
    Cell();
    explicit Cell(std::unique_ptr<CellState> state);
    Cell(const Cell& other);
    Cell& operator=(const Cell& other);
    Cell(Cell&& other) noexcept = default;
    Cell& operator=(Cell&& other) noexcept = default;

    const CellState& state() const;
    bool isAlive() const;
    bool isFixed() const;
    void setState(std::unique_ptr<CellState> state);
    std::unique_ptr<CellState> nextState(const Rule& rule, int aliveNeighbors) const;

private:
    std::unique_ptr<CellState> state_;
};

#endif
