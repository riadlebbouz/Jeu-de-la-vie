#include "Game.h"
#include "Rule.h"

#include <memory>

#include "CellState.h"

bool testGame()
{
    Grid blinker(5, 5);
    blinker.setCell(1, 2, std::make_unique<AliveState>());
    blinker.setCell(2, 2, std::make_unique<AliveState>());
    blinker.setCell(3, 2, std::make_unique<AliveState>());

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
    block.setCell(1, 1, std::make_unique<AliveState>());
    block.setCell(1, 2, std::make_unique<AliveState>());
    block.setCell(2, 1, std::make_unique<AliveState>());
    block.setCell(2, 2, std::make_unique<AliveState>());

    Game stable(block, std::make_unique<ConwayRule>(), 10);
    if (stable.step())
    {
        return false;
    }
    return stable.isFinished();
}
