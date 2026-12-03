#ifndef RENDERER_H
#define RENDERER_H

class Grid;

class Renderer
{
public:
    virtual ~Renderer() = default;
    virtual void render(const Grid& grid, int iteration) = 0;
    virtual bool isRunning() const = 0;
    virtual bool shouldStep();
};

#endif
