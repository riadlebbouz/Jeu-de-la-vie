#include "Cell.hpp"

Cell::Cell() : state_(std::make_unique<DeadState>())
{
}

Cell::Cell(std::unique_ptr<CellState> state) : state_(std::move(state))
{
    if (!state_)
    {
        state_ = std::make_unique<DeadState>();
    }
}

Cell::Cell(const Cell& other) : state_(other.state_ ? other.state_->clone() : nullptr)
{
}

Cell& Cell::operator=(const Cell& other)
{
    if (this != &other)
    {
        state_ = other.state_ ? other.state_->clone() : nullptr;
    }
    return *this;
}

const CellState& Cell::state() const
{
    return *state_;
}

bool Cell::isAlive() const
{
    return state_->isAlive();
}

bool Cell::isFixed() const
{
    return state_->isFixed();
}

void Cell::setState(std::unique_ptr<CellState> state)
{
    state_ = state ? std::move(state) : std::make_unique<DeadState>();
}

std::unique_ptr<CellState> Cell::nextState(const Rule& rule, int aliveNeighbors) const
{
    if (state_->isFixed())
    {
        return state_->clone();
    }
    return makeCellState(rule.nextState(state_->isAlive(), aliveNeighbors));
}
