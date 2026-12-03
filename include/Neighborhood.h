#ifndef NEIGHBORHOOD_H
#define NEIGHBORHOOD_H
#include <memory>
#include <utility>
#include <vector>

class Neighborhood {
public:
    virtual ~Neighborhood() = default;
    virtual std::vector<std::pair<int, int>>
    neighbors(int r, int c, int rows, int cols) const = 0;
    virtual std::unique_ptr<Neighborhood> clone() const = 0;
};

class BoundedNeighborhood : public Neighborhood {
public:
    std::vector<std::pair<int, int>>
    neighbors(int r, int c, int rows, int cols) const override;
    std::unique_ptr<Neighborhood> clone() const override;
};

class ToroidalNeighborhood : public Neighborhood {
public:
    std::vector<std::pair<int, int>>
    neighbors(int r, int c, int rows, int cols) const override;
    std::unique_ptr<Neighborhood> clone() const override;
};

#endif