#ifndef RULE_H
#define RULE_H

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
