#include "CellState.h"

bool AliveState::isAlive() const {
    return true;
}

std::unique_ptr<CellState> AliveState::clone() const {
    return std::make_unique<AliveState>();
}

bool DeadState::isAlive() const {
    return false;
}

std::unique_ptr<CellState> DeadState::clone() const {
    return std::make_unique<DeadState>();
}

ObstacleState::ObstacleState(bool alive)
    : alive(alive)
{
}

bool ObstacleState::isAlive() const {
    return alive;
}

bool ObstacleState::isFixed() const {
    return true;
}

std::unique_ptr<CellState> ObstacleState::clone() const {
    return std::make_unique<ObstacleState>(alive);
}