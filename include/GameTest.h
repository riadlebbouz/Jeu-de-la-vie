#ifndef GAMETEST_H
#define GAMETEST_H

class Grid;
class Rule;

class GameTest {
public:
    static bool checkAfterIterations(const Grid& initial, const Grid& expected, int iterations, const Rule& rule);
};

#endif