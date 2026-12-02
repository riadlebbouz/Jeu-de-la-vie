#ifndef NEIGHBORHOOD_HPP
#define NEIGHBORHOOD_HPP

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

class Neighborhood
{
public:
    using Position = std::pair<std::size_t, std::size_t>;

    virtual ~Neighborhood() = default;
    virtual std::vector<Position> neighbors(std::size_t row, std::size_t col,
                                            std::size_t rows, std::size_t cols) const = 0;
    virtual std::unique_ptr<Neighborhood> clone() const = 0;
};

class BoundedNeighborhood : public Neighborhood
{
public:
    std::vector<Position> neighbors(std::size_t row, std::size_t col,
                                    std::size_t rows, std::size_t cols) const override;
    std::unique_ptr<Neighborhood> clone() const override;
};

class ToroidalNeighborhood : public Neighborhood
{
public:
    std::vector<Position> neighbors(std::size_t row, std::size_t col,
                                    std::size_t rows, std::size_t cols) const override;
    std::unique_ptr<Neighborhood> clone() const override;
};

#endif
