#include "Neighborhood.h"

std::vector<std::pair<int, int>>
BoundedNeighborhood::neighbors(int r, int c, int rows, int cols) const {
    std::vector<std::pair<int, int>> result;
    result.reserve(8);

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            int nr = r + dr;
            int nc = c + dc;
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                result.emplace_back(nr, nc);
            }
        }
    }
    return result;
}

std::unique_ptr<Neighborhood> BoundedNeighborhood::clone() const {
    return std::make_unique<BoundedNeighborhood>();
}

std::vector<std::pair<int, int>>
ToroidalNeighborhood::neighbors(int r, int c, int rows, int cols) const {
    std::vector<std::pair<int, int>> result;
    result.reserve(8);

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            int nr = (r + dr + rows) % rows;  
            int nc = (c + dc + cols) % cols;
            result.emplace_back(nr, nc);
        }
    }
    return result;
}

std::unique_ptr<Neighborhood> ToroidalNeighborhood::clone() const {
    return std::make_unique<ToroidalNeighborhood>();
}