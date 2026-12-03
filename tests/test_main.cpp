#include <iostream>

bool testRule();
bool testGame();
bool testIo();

int main()
{
    const bool ok = testRule() && testGame() && testIo();
    if (!ok)
    {
        std::cerr << "PERSON B TESTS FAILED\n";
        return 1;
    }
    std::cout << "PERSON B TESTS PASSED\n";
    return 0;
}
