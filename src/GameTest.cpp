#include "GameTest.h"
#include "Grid.h"
#include "Rule.h"

bool GameTest::checkAfterIterations(const Grid& initial, const Grid& expected, int iterations, const Rule& rule) {
    Grid current(initial);
    for (int i = 0; i < iterations; ++i) {
        current = current.nextGeneration(rule);
    }
    return current == expected;
}