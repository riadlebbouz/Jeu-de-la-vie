#include "SFMLRenderer.h"

#include <algorithm>

#include "Grid.h"

namespace
{
sf::Color colorFor(const Grid& grid, int row, int col)
{
    const bool alive = grid.isAlive(row, col);
    if (grid.isFixed(row, col))
    {
        return alive ? sf::Color(230, 90, 80) : sf::Color(120, 60, 60);
    }
    return alive ? sf::Color(235, 235, 235) : sf::Color(24, 24, 28);
}
}

SFMLRenderer::SFMLRenderer(int rows, int cols, int cellSize, int delayMs)
    : window(sf::VideoMode(static_cast<unsigned int>(cols * cellSize),
                           static_cast<unsigned int>(rows * cellSize)),
             "Game of Life - POO"),
      cellSize(cellSize),
      delay(sf::milliseconds(delayMs))
{
    window.setFramerateLimit(60);
}

void SFMLRenderer::render(const Grid& grid, int iteration)
{
    (void)iteration;

    handleEvents();
    if (!window.isOpen())
    {
        return;
    }

    window.clear(sf::Color(12, 12, 16));

    const float size = static_cast<float>(cellSize - 1);
    sf::RectangleShape cell(sf::Vector2f(size, size));

    for (int row = 0; row < grid.getRows(); ++row)
    {
        for (int col = 0; col < grid.getCols(); ++col)
        {
            cell.setPosition(sf::Vector2f(static_cast<float>(col * cellSize),
                                          static_cast<float>(row * cellSize)));
            cell.setFillColor(colorFor(grid, row, col));
            window.draw(cell);
        }
    }

    window.display();
    sf::sleep(delay);
}

bool SFMLRenderer::isRunning() const
{
    return window.isOpen();
}

void SFMLRenderer::handleEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window.close();
        }
        else if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::Escape)
            {
                window.close();
            }
            else if (event.key.code == sf::Keyboard::Up)
            {
                delay = std::max(sf::milliseconds(10), delay - sf::milliseconds(10));
            }
            else if (event.key.code == sf::Keyboard::Down)
            {
                delay = std::min(sf::milliseconds(2000), delay + sf::milliseconds(10));
            }
        }
    }
}
