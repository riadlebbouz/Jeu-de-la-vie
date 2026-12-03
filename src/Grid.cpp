#include "Grid.h"
#include "Rule.h"
#include <stdexcept>

Grid::Grid(int nbRows, int nbCols)
    : Grid(nbRows, nbCols, std::make_unique<BoundedNeighborhood>())
{
}

Grid::Grid(int nbRows, int nbCols, std::unique_ptr<Neighborhood> nbh)
    : rows(nbRows),
      cols(nbCols),
      neighborhood(std::move(nbh)) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("la grille doit avoir au moins une ligne et une colonne");
    }
    if (!neighborhood) {
        neighborhood = std::make_unique<BoundedNeighborhood>();
    }
    cells.resize(rows * cols);
}

Grid::Grid(const Grid& other)
    : rows(other.rows),
      cols(other.cols),
      cells(other.cells),
      neighborhood(other.neighborhood->clone())
{
}

Grid& Grid::operator=(const Grid& other) {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        cells = other.cells;
        neighborhood = other.neighborhood->clone();
    }
    return *this;
}

int Grid::getRows() const {
    return rows;
}

int Grid::getCols() const {
    return cols;
}

int Grid::index(int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= cols) {
        throw std::out_of_range("case en dehors de la grille");
    }
    return r * cols + c;
}

bool Grid::isAlive(int r, int c) const {
    return cells[index(r, c)].isAlive();
}

bool Grid::isFixed(int r, int c) const {
    return cells[index(r, c)].isFixed();
}

void Grid::setCell(int r, int c, std::unique_ptr<CellState> state) {
    cells[index(r, c)].setState(std::move(state));
}

void Grid::setNeighborhood(std::unique_ptr<Neighborhood> nbh) {
    if (nbh) {
        neighborhood = std::move(nbh);
    }
}

int Grid::countAliveNeighbors(int r, int c) const {
    int count = 0;
    for (const auto& [nr, nc] : neighborhood->neighbors(r, c, rows, cols)) {
        if (isAlive(nr, nc)) {
            ++count;
        }
    }
    return count;
}

Grid Grid::nextGeneration(const Rule& rule) const {
    Grid next(rows, cols, neighborhood->clone());
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (isFixed(r, c)) {
                next.setCell(r, c, std::make_unique<ObstacleState>(isAlive(r, c)));
            } else {
                const bool alive = rule.nextState(isAlive(r, c), countAliveNeighbors(r, c));
                next.setCell(r, c, alive ? std::unique_ptr<CellState>(std::make_unique<AliveState>())
                                         : std::unique_ptr<CellState>(std::make_unique<DeadState>()));
            }
        }
    }
    return next;
}

bool Grid::operator==(const Grid& other) const {
    if (rows != other.rows || cols != other.cols) {
        return false;
    }
    for (int i = 0; i < rows * cols; ++i) {
        if (cells[i].isAlive() != other.cells[i].isAlive()) {
            return false;
        }
    }
    return true;
}

bool Grid::operator!=(const Grid& other) const {
    return !(*this == other);
}