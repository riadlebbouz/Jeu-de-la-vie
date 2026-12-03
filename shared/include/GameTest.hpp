#ifndef GAME_TEST_HPP
#define GAME_TEST_HPP

#include <iosfwd>

#include "Grid.hpp"

class GameTest
{
public:
    static bool check(const Grid& initial, int iterations, const Grid& expected);
    static bool runAllUnitTests(std::ostream& output);
};

#endif
