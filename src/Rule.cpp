#include "Rule.hpp"

bool ConwayRule::nextState(bool alive, int aliveNeighbors) const
{
    if (alive)
    {
        return aliveNeighbors == 2 || aliveNeighbors == 3;
    }
    return aliveNeighbors == 3;
}

std::unique_ptr<Rule> ConwayRule::clone() const
{
    return std::make_unique<ConwayRule>();
}
