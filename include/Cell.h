#ifndef CELL_H
#define CELL_H
#include <memory>
#include "CellState.h"

class Cell {
public:
    Cell();                                       
    explicit Cell(std::unique_ptr<CellState> state);
    Cell(const Cell& other);
    Cell& operator=(const Cell& other);
    Cell(Cell&&) = default;
    Cell& operator=(Cell&&) = default;

    bool isAlive() const;
    bool isFixed() const;
    void setState(std::unique_ptr<CellState> newState);

private:
    std::unique_ptr<CellState> state;
};

#endif
