#include "GameTest.h"
#include "Grid.h"
#include "GridLoader.h"
#include "Rule.h"
#include "test_util.h"

int main() {
    ConwayRule rule;

    Grid glider = GridLoader::load("examples/glider.txt");
    Grid glider4 = GridLoader::load("tests/expected/glider_4.txt");
    CHECK(GameTest::checkAfterIterations(glider, glider4, 4, rule));
    CHECK(!GameTest::checkAfterIterations(glider, glider4, 3, rule));

    Grid blinker(5, 5);
    blinker.setCell(2, 1, std::make_unique<AliveState>());
    blinker.setCell(2, 2, std::make_unique<AliveState>());
    blinker.setCell(2, 3, std::make_unique<AliveState>());
    Grid vertical(5, 5);
    vertical.setCell(1, 2, std::make_unique<AliveState>());
    vertical.setCell(2, 2, std::make_unique<AliveState>());
    vertical.setCell(3, 2, std::make_unique<AliveState>());
    CHECK(GameTest::checkAfterIterations(blinker, vertical, 1, rule));
    CHECK(GameTest::checkAfterIterations(blinker, blinker, 2, rule));

    Grid block(4, 4);
    block.setCell(1, 1, std::make_unique<AliveState>());
    block.setCell(1, 2, std::make_unique<AliveState>());
    block.setCell(2, 1, std::make_unique<AliveState>());
    block.setCell(2, 2, std::make_unique<AliveState>());
    CHECK(GameTest::checkAfterIterations(block, block, 10, rule));

    Grid obstacles(3, 3);
    obstacles.setCell(0, 0, std::make_unique<ObstacleState>(true));
    obstacles.setCell(2, 2, std::make_unique<ObstacleState>(false));
    CHECK(GameTest::checkAfterIterations(obstacles, obstacles, 5, rule));

    CHECK(GameTest::checkAfterIterations(glider, glider, 0, rule));

    return testSummary("test_gametest");
}