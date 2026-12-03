#ifndef GAME_H
#define GAME_H

#include <memory>

#include "Grid.h"
#include "Renderer.h"
#include "Rule.h"

class Game
{
public:
    Game(Grid grid, std::unique_ptr<Rule> rule, int maxIterations = 1000);

    bool step();
    void run(Renderer& renderer);
    bool isFinished() const;

    const Grid& getGrid() const;
    const Grid& grid() const;
    int getIteration() const;

private:
    Grid grid_;
    std::unique_ptr<Rule> rule_;
    int iteration_;
    int maxIterations_;
    bool lastChanged_;
};

#endif
