#include "Cell.h"
#include "CellState.h"
#include "test_util.h"

#include <vector>

int main() {
    CHECK(AliveState().isAlive());
    CHECK(!AliveState().isFixed());
    CHECK(!DeadState().isAlive());
    CHECK(!DeadState().isFixed());
    CHECK(ObstacleState(true).isAlive());
    CHECK(ObstacleState(true).isFixed());
    CHECK(!ObstacleState(false).isAlive());
    CHECK(ObstacleState(false).isFixed());

    std::unique_ptr<CellState> copy = ObstacleState(true).clone();
    CHECK(copy->isAlive() && copy->isFixed());

    Cell cell;
    CHECK(!cell.isAlive());

    cell.setState(std::make_unique<AliveState>());
    CHECK(cell.isAlive());
    cell.setState(nullptr);
    CHECK(cell.isAlive());

    Cell empty(nullptr);
    CHECK(!empty.isAlive());

    Cell original(std::make_unique<AliveState>());
    Cell other(original);
    other.setState(std::make_unique<DeadState>());
    CHECK(original.isAlive());
    CHECK(!other.isAlive());

    Cell target;
    target = Cell(std::make_unique<ObstacleState>(false));
    CHECK(target.isFixed() && !target.isAlive());

    std::vector<Cell> cells(3);
    cells[1].setState(std::make_unique<AliveState>());
    std::vector<Cell> cellsCopy = cells;
    cells[1].setState(std::make_unique<DeadState>());
    CHECK(cellsCopy[1].isAlive());

    return testSummary("test_cell");
}