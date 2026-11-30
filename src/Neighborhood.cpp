#include "Neighborhood.hpp"

namespace
{
const int offsets[8][2] = {
    {-1, -1}, {-1, 0}, {-1, 1},
    {0, -1},           {0, 1},
    {1, -1},  {1, 0},  {1, 1}
};
}

std::vector<Neighborhood::Position> BoundedNeighborhood::neighbors(std::size_t row, std::size_t col,
                                                                   std::size_t rows, std::size_t cols) const
{
    std::vector<Position> result;
    result.reserve(8);

    for (const auto& offset : offsets)
    {
        const long long r = static_cast<long long>(row) + offset[0];
        const long long c = static_cast<long long>(col) + offset[1];
        if (r >= 0 && r < static_cast<long long>(rows) && c >= 0 && c < static_cast<long long>(cols))
        {
            result.emplace_back(static_cast<std::size_t>(r), static_cast<std::size_t>(c));
        }
    }
    return result;
}

std::unique_ptr<Neighborhood> BoundedNeighborhood::clone() const
{
    return std::make_unique<BoundedNeighborhood>();
}

std::vector<Neighborhood::Position> ToroidalNeighborhood::neighbors(std::size_t row, std::size_t col,
                                                                    std::size_t rows, std::size_t cols) const
{
    std::vector<Position> result;
    result.reserve(8);

    for (const auto& offset : offsets)
    {
        const auto r = static_cast<std::size_t>(
            (static_cast<long long>(row) + offset[0] + static_cast<long long>(rows)) % static_cast<long long>(rows));
        const auto c = static_cast<std::size_t>(
            (static_cast<long long>(col) + offset[1] + static_cast<long long>(cols)) % static_cast<long long>(cols));
        result.emplace_back(r, c);
    }
    return result;
}

std::unique_ptr<Neighborhood> ToroidalNeighborhood::clone() const
{
    return std::make_unique<ToroidalNeighborhood>();
}
