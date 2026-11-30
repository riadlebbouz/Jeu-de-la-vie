#ifndef SFMLRENDERER_H
#define SFMLRENDERER_H
#include <SFML/Graphics.hpp>
#include "Renderer.h"

class Grid;

class SFMLRenderer : public Renderer {
public:
    SFMLRenderer(int rows, int cols, int cellSize = 20, int delayMs = 200);
    void render(const Grid& grid, int iteration) override;
    bool isRunning() const override;

private:
    sf::RenderWindow window;
    int cellSize;
    sf::Time delay;

    void handleEvents();
};

#endif