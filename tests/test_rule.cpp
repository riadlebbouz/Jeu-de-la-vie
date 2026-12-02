#include "Rule.hpp"

#include <memory>

bool testRule()
{
    ConwayRule rule;
    if (rule.nextState(false, 3) != true)
    {
        return false;
    }
    if (rule.nextState(false, 2) != false)
    {
        return false;
    }
    if (rule.nextState(true, 2) != true)
    {
        return false;
    }
    if (rule.nextState(true, 3) != true)
    {
        return false;
    }
    if (rule.nextState(true, 4) != false)
    {
        return false;
    }
    const std::unique_ptr<Rule> copy = rule.clone();
    return copy && copy->nextState(false, 3);
}
