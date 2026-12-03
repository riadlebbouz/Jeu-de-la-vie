#include "Game.hpp"
#include "Rule.hpp"

#include <memory>

#include "CellState.hpp"

bool testGame()
{
    Grid blinker(5, 5);
    blinker.setCell(1, 2, makeCellState(1));
    blinker.setCell(2, 2, makeCellState(1));
    blinker.setCell(3, 2, makeCellState(1));

    Game game(blinker, std::make_unique<ConwayRule>(), 2);
    if (!game.step() || game.getIteration() != 1)
    {
        return false;
    }
    if (!game.step() || game.getIteration() != 2)
    {
        return false;
    }
    if (!game.isFinished())
    {
        return false;
    }

    Grid block(4, 4);
    block.setCell(1, 1, makeCellState(1));
    block.setCell(1, 2, makeCellState(1));
    block.setCell(2, 1, makeCellState(1));
    block.setCell(2, 2, makeCellState(1));

    Game stable(block, std::make_unique<ConwayRule>(), 10);
    if (stable.step())
    {
        return false;
    }
    return stable.isFinished();
}
