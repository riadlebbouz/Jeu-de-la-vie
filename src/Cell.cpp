#include "Cell.h"

Cell::Cell()
    : state(std::make_unique<DeadState>())
{
}

Cell::Cell(std::unique_ptr<CellState> state)
    : state(state ? std::move(state) : std::make_unique<DeadState>())
{
}

Cell::Cell(const Cell& other)
    : state(other.state->clone())
{
}

Cell& Cell::operator=(const Cell& other)
{
    if (this != &other)
    {
        state = other.state->clone();
    }
    return *this;
}

bool Cell::isAlive() const
{
    return state->isAlive();
}

bool Cell::isFixed() const
{
    return state->isFixed();
}

void Cell::setState(std::unique_ptr<CellState> newState)
{
    if (newState)
    {
        state = std::move(newState);
    }
}