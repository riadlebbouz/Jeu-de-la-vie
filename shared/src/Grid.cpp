#include "Grid.hpp"

#include <stdexcept>

Grid::Grid(std::size_t rows, std::size_t cols, std::unique_ptr<Neighborhood> neighborhood)
    : rows_(rows),
      cols_(cols),
      cells_(rows * cols),
      neighborhood_(neighborhood ? std::move(neighborhood) : std::make_unique<BoundedNeighborhood>())
{
    if (rows == 0 || cols == 0)
    {
        throw std::invalid_argument("grid dimensions must be positive");
    }
}

Grid::Grid(const Grid& other)
    : rows_(other.rows_),
      cols_(other.cols_),
      cells_(other.cells_),
      neighborhood_(other.neighborhood_ ? other.neighborhood_->clone() : nullptr)
{
}

Grid& Grid::operator=(const Grid& other)
{
    if (this != &other)
    {
        rows_ = other.rows_;
        cols_ = other.cols_;
        cells_ = other.cells_;
        neighborhood_ = other.neighborhood_ ? other.neighborhood_->clone() : nullptr;
    }
    return *this;
}

std::size_t Grid::getRows() const
{
    return rows_;
}

std::size_t Grid::getCols() const
{
    return cols_;
}

std::size_t Grid::rows() const
{
    return rows_;
}

std::size_t Grid::cols() const
{
    return cols_;
}

Cell& Grid::at(std::size_t row, std::size_t col)
{
    if (row >= rows_ || col >= cols_)
    {
        throw std::out_of_range("grid coordinates out of range");
    }
    return cells_[row * cols_ + col];
}

const Cell& Grid::at(std::size_t row, std::size_t col) const
{
    if (row >= rows_ || col >= cols_)
    {
        throw std::out_of_range("grid coordinates out of range");
    }
    return cells_[row * cols_ + col];
}

bool Grid::isAlive(std::size_t row, std::size_t col) const
{
    return at(row, col).isAlive();
}

void Grid::setCell(std::size_t row, std::size_t col, std::unique_ptr<CellState> state)
{
    at(row, col).setState(std::move(state));
}

void Grid::setNeighborhood(std::unique_ptr<Neighborhood> neighborhood)
{
    if (neighborhood)
    {
        neighborhood_ = std::move(neighborhood);
    }
}

int Grid::countAliveNeighbors(std::size_t row, std::size_t col) const
{
    int alive = 0;
    for (const auto& position : neighborhood_->neighbors(row, col, rows_, cols_))
    {
        if (isAlive(position.first, position.second))
        {
            ++alive;
        }
    }
    return alive;
}

Grid Grid::nextGeneration(const Rule& rule) const
{
    Grid next(rows_, cols_, neighborhood_ ? neighborhood_->clone() : nullptr);

    for (std::size_t row = 0; row < rows_; ++row)
    {
        for (std::size_t col = 0; col < cols_; ++col)
        {
            const Cell& current = at(row, col);
            next.setCell(row, col, current.nextState(rule, countAliveNeighbors(row, col)));
        }
    }
    return next;
}

bool Grid::operator==(const Grid& other) const
{
    if (rows_ != other.rows_ || cols_ != other.cols_)
    {
        return false;
    }
    for (std::size_t i = 0; i < cells_.size(); ++i)
    {
        if (cells_[i].state().code() != other.cells_[i].state().code())
        {
            return false;
        }
    }
    return true;
}

bool Grid::operator!=(const Grid& other) const
{
    return !(*this == other);
}
