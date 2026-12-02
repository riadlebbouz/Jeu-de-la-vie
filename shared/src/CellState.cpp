#include "CellState.hpp"

#include <stdexcept>

bool CellState::isFixed() const
{
    return false;
}

bool DeadState::isAlive() const
{
    return false;
}

int DeadState::code() const
{
    return 0;
}

std::unique_ptr<CellState> DeadState::clone() const
{
    return std::make_unique<DeadState>();
}

bool AliveState::isAlive() const
{
    return true;
}

int AliveState::code() const
{
    return 1;
}

std::unique_ptr<CellState> AliveState::clone() const
{
    return std::make_unique<AliveState>();
}

ObstacleState::ObstacleState(bool alive) : alive_(alive)
{
}

bool ObstacleState::isAlive() const
{
    return alive_;
}

bool ObstacleState::isFixed() const
{
    return true;
}

int ObstacleState::code() const
{
    return alive_ ? 2 : 3;
}

std::unique_ptr<CellState> ObstacleState::clone() const
{
    return std::make_unique<ObstacleState>(alive_);
}

std::unique_ptr<CellState> makeCellState(int code)
{
    switch (code)
    {
    case 0:
        return std::make_unique<DeadState>();
    case 1:
        return std::make_unique<AliveState>();
    case 2:
        return std::make_unique<ObstacleState>(true);
    case 3:
        return std::make_unique<ObstacleState>(false);
    default:
        throw std::invalid_argument("invalid cell state code: " + std::to_string(code));
    }
}
