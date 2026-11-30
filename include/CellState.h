#ifndef CELLSTATE_H
#define CELLSTATE_H
#include <memory>

class CellState {
public:
    virtual ~CellState() = default;
    virtual bool isAlive() const = 0;
    virtual bool isFixed() const { return false; }
    virtual std::unique_ptr<CellState> clone() const = 0;
};

class AliveState : public CellState {
public:
    bool isAlive() const override;
    std::unique_ptr<CellState> clone() const override;
};

class DeadState : public CellState {
public:
    bool isAlive() const override;
    std::unique_ptr<CellState> clone() const override;
};

class ObstacleState : public CellState {
public:
    explicit ObstacleState(bool alive);
    bool isAlive() const override;
    bool isFixed() const override;
    std::unique_ptr<CellState> clone() const override;

private:
    bool alive;
};

#endif