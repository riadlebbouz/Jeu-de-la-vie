#include "Neighborhood.h"
#include "test_util.h"
#include <algorithm>

static bool contains(const std::vector<std::pair<int, int>>& list, int r, int c){
    return std::find(list.begin(), list.end(), std::make_pair(r, c)) != list.end();
}

int main() {
    BoundedNeighborhood bounded;

    CHECK(bounded.neighbors(0, 0, 5, 5).size() == 3);
    CHECK(bounded.neighbors(4, 4, 5, 5).size() == 3);
    CHECK(bounded.neighbors(0, 2, 5, 5).size() == 5);
    CHECK(bounded.neighbors(2, 2, 5, 5).size() == 8);

    CHECK(!contains(bounded.neighbors(2, 2, 5, 5), 2, 2));

    CHECK(bounded.neighbors(0, 0, 1, 1).empty());

    ToroidalNeighborhood toroidal;

    CHECK(toroidal.neighbors(0, 0, 5, 5).size() == 8);
    CHECK(toroidal.neighbors(2, 2, 5, 5).size() == 8);

    auto corner = toroidal.neighbors(0, 0, 5, 5);
    CHECK(contains(corner, 4, 4));
    CHECK(contains(corner, 0, 4));
    CHECK(contains(corner, 4, 0));

    CHECK(bounded.clone()->neighbors(0, 0, 5, 5).size() == 3);
    CHECK(toroidal.clone()->neighbors(0, 0, 5, 5).size() == 8);

    return testSummary("test_neighborhood");
}