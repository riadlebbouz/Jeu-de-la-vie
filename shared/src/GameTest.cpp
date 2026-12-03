#include "GameTest.hpp"

#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Game.hpp"
#include "Neighborhood.hpp"
#include "Rule.hpp"

namespace
{
Grid makeGrid(std::initializer_list<std::initializer_list<int>> values)
{
    if (values.size() == 0 || values.begin()->size() == 0)
    {
        throw std::invalid_argument("test grid must not be empty");
    }

    const std::size_t cols = values.begin()->size();
    Grid grid(values.size(), cols);
    std::size_t row = 0;
    for (const auto& line : values)
    {
        if (line.size() != cols)
        {
            throw std::invalid_argument("test grid rows must have equal length");
        }
        std::size_t col = 0;
        for (int value : line)
        {
            grid.setCell(row, col, makeCellState(value));
            ++col;
        }
        ++row;
    }
    return grid;
}

bool checkResult(std::ostream& output, const std::string& name, bool result)
{
    output << (result ? "[PASS] " : "[FAIL] ") << name << '\n';
    return result;
}
}

bool GameTest::check(const Grid& initial, int iterations, const Grid& expected)
{
    Game game(initial, std::make_unique<ConwayRule>(), iterations > 0 ? iterations : 1);
    for (int i = 0; i < iterations; ++i)
    {
        game.step();
    }
    return game.getGrid() == expected;
}

bool GameTest::runAllUnitTests(std::ostream& output)
{
    bool allPassed = true;

    const Grid blinker = makeGrid({
        {0, 0, 0},
        {1, 1, 1},
        {0, 0, 0}
    });
    const Grid verticalBlinker = makeGrid({
        {0, 1, 0},
        {0, 1, 0},
        {0, 1, 0}
    });

    allPassed &= checkResult(output, "blinker after 1 iteration",
                             GameTest::check(blinker, 1, verticalBlinker));
    allPassed &= checkResult(output, "blinker after 2 iterations",
                             GameTest::check(blinker, 2, blinker));

    const Grid block = makeGrid({
        {1, 1},
        {1, 1}
    });
    allPassed &= checkResult(output, "block is stable after 5 iterations",
                             GameTest::check(block, 5, block));

    const Grid glider = makeGrid({
        {0, 1, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {1, 1, 1, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    });
    const Grid gliderAfterFour = makeGrid({
        {0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    });
    allPassed &= checkResult(output, "glider after 4 iterations",
                             GameTest::check(glider, 4, gliderAfterFour));

    const Grid obstacle = makeGrid({
        {0, 0, 0},
        {0, 2, 0},
        {0, 0, 0}
    });
    allPassed &= checkResult(output, "obstacle remains unchanged",
                             GameTest::check(obstacle, 3, obstacle));

    Grid edgeBlinker = makeGrid({
        {0, 0, 1},
        {0, 0, 1},
        {0, 0, 1}
    });
    edgeBlinker.setNeighborhood(std::make_unique<ToroidalNeighborhood>());
    const Grid wrappedBlinker = makeGrid({
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    });
    allPassed &= checkResult(output, "toroidal neighbor wrapping",
                             GameTest::check(edgeBlinker, 1, wrappedBlinker));

    return allPassed;
}
