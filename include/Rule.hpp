#ifndef RULE_HPP
#define RULE_HPP

#include <memory>

class Rule
{
public:
    virtual ~Rule() = default;
    virtual bool nextState(bool alive, int aliveNeighbors) const = 0;
    virtual std::unique_ptr<Rule> clone() const = 0;
};

class ConwayRule : public Rule
{
public:
    bool nextState(bool alive, int aliveNeighbors) const override;
    std::unique_ptr<Rule> clone() const override;
};

#endif
