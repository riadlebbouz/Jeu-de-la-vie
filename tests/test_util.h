#ifndef TEST_UTIL_H
#define TEST_UTIL_H
#include <iostream>

inline int testsPassed = 0;
inline int testsFailed = 0;

#define CHECK(condition)                                                   \
    do {                                                                   \
        if (condition) {                                                   \
            ++testsPassed;                                                 \
        } else {                                                           \
            ++testsFailed;                                                 \
            std::cout << "  ECHEC ligne " << __LINE__ << " : " #condition  \
                      << '\n';                                             \
        }                                                                  \
    } while (false)

inline int testSummary(const char* name) {
    std::cout << name << " : " << testsPassed << " réussi(s), " << testsFailed << " échec(s)\n";
    return testsFailed == 0 ? 0 : 1;
}

#endif