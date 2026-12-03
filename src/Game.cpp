#include "Game.hpp"

#include <stdexcept>

Game::Game(Grid grid, std::unique_ptr<Rule> rule, int maxIterations)
    : grid_(std::move(grid)),
      rule_(std::move(rule)),
      iteration_(0),
      maxIterations_(maxIterations),
      lastChanged_(true)
{
    if (!rule_)
    {
        throw std::invalid_argument("game requires a rule");
    }
    if (maxIterations_ <= 0)
    {
        throw std::invalid_argument("maxIterations must be positive");
    }
}

bool Game::step()
{
    Grid next = grid_.nextGeneration(*rule_);
    lastChanged_ = (next != grid_);
    grid_ = std::move(next);
    ++iteration_;
    return lastChanged_;
}

void Game::run(Renderer& renderer)
{
    renderer.render(grid_, iteration_);

    while (!isFinished() && renderer.isRunning())
    {
        if (renderer.shouldStep() && !step())
        {
            renderer.render(grid_, iteration_);
            break;
        }
        renderer.render(grid_, iteration_);
    }
}

bool Game::isFinished() const
{
    return iteration_ >= maxIterations_ || !lastChanged_;
}

const Grid& Game::getGrid() const
{
    return grid_;
}

const Grid& Game::grid() const
{
    return grid_;
}

int Game::getIteration() const
{
    return iteration_;
}
