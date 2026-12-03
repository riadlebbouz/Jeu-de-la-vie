#include "Grid.h"
#include "test_util.h"
#include <stdexcept>

int main() {
    Grid grid(3, 4);
    CHECK(grid.getRows() == 3);
    CHECK(grid.getCols() == 4);
    CHECK(!grid.isAlive(0, 0));
    CHECK(!grid.isAlive(2, 3));

    grid.setCell(0, 0, std::make_unique<AliveState>());
    grid.setCell(1, 1, std::make_unique<AliveState>());
    grid.setCell(2, 2, std::make_unique<ObstacleState>(true));
    CHECK(grid.isAlive(1, 1));
    CHECK(grid.isFixed(2, 2));
    CHECK(!grid.isFixed(1, 1));

    CHECK(grid.countAliveNeighbors(1, 1) == 2);
    CHECK(grid.countAliveNeighbors(0, 1) == 2);
    CHECK(grid.countAliveNeighbors(0, 3) == 0);

    Grid copy(grid);
    CHECK(copy == grid);
    copy.setCell(1, 1, std::make_unique<DeadState>());
    CHECK(copy != grid);
    CHECK(grid.isAlive(1, 1));

    Grid other(1, 1);
    other = grid;
    CHECK(other == grid);
    CHECK(other.getCols() == 4);

    CHECK(Grid(2, 3) != Grid(3, 2));

    bool thrown = false;
    try {
        grid.isAlive(3, 0);
    }
    catch (const std::out_of_range&) {
        thrown = true;
    }
    CHECK(thrown);

    thrown = false;
    try {
        Grid invalid(0, 5);
    }
    catch (const std::invalid_argument&) {
        thrown = true;
    }
    CHECK(thrown);

    Grid torus(3, 3, std::make_unique<ToroidalNeighborhood>());
    torus.setCell(0, 0, std::make_unique<AliveState>());
    CHECK(torus.countAliveNeighbors(2, 2) == 1);

    Grid torusCopy(torus);
    CHECK(torusCopy.countAliveNeighbors(2, 2) == 1);

    return testSummary("test_grid");
}