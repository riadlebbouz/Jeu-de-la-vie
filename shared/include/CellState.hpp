#ifndef CELL_STATE_HPP
#define CELL_STATE_HPP

#include <memory>

class CellState
{
public:
    virtual ~CellState() = default;
    virtual bool isAlive() const = 0;
    virtual bool isFixed() const;
    virtual int code() const = 0;
    virtual std::unique_ptr<CellState> clone() const = 0;
};

class DeadState : public CellState
{
public:
    bool isAlive() const override;
    int code() const override;
    std::unique_ptr<CellState> clone() const override;
};

class AliveState : public CellState
{
public:
    bool isAlive() const override;
    int code() const override;
    std::unique_ptr<CellState> clone() const override;
};

class ObstacleState : public CellState
{
public:
    explicit ObstacleState(bool alive);
    bool isAlive() const override;
    bool isFixed() const override;
    int code() const override;
    std::unique_ptr<CellState> clone() const override;

private:
    bool alive_;
};

std::unique_ptr<CellState> makeCellState(int code);

#endif
