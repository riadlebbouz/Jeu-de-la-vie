#ifdef WITH_SFML

#include "SFMLRenderer.hpp"

#include <algorithm>

#include <SFML/Graphics.hpp>

#include "CellState.hpp"

namespace
{
sf::Color colorFor(const CellState& state)
{
    switch (state.code())
    {
    case 0:
        return sf::Color(24, 24, 28);
    case 1:
        return sf::Color(235, 235, 235);
    case 2:
        return sf::Color(230, 90, 80);
    default:
        return sf::Color(90, 110, 150);
    }
}
}

SFMLRenderer::SFMLRenderer(std::size_t cellSize, sf::Time delay)
    : cellSize_(cellSize),
      delay_(delay),
      paused_(false),
      manualStep_(false)
{
}

void SFMLRenderer::render(const Grid& grid, int iteration)
{
    (void)iteration;

    if (!window_)
    {
        const auto width = static_cast<unsigned int>(grid.getCols() * cellSize_);
        const auto height = static_cast<unsigned int>(grid.getRows() * cellSize_);
        window_ = std::make_unique<sf::RenderWindow>(sf::VideoMode(width, height), "Game of Life - POO");
        window_->setFramerateLimit(60);
    }

    handleEvents();
    if (window_->isOpen())
    {
        draw(grid);
        sf::sleep(delay_);
    }
}

bool SFMLRenderer::isRunning() const
{
    return window_ && window_->isOpen();
}

bool SFMLRenderer::shouldStep()
{
    if (paused_ && manualStep_)
    {
        manualStep_ = false;
        return true;
    }
    return !paused_;
}

void SFMLRenderer::handleEvents()
{
    sf::Event event;
    while (window_->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window_->close();
        }
        else if (event.type == sf::Event::KeyPressed)
        {
            switch (event.key.code)
            {
            case sf::Keyboard::Escape:
                window_->close();
                break;
            case sf::Keyboard::Space:
                paused_ = !paused_;
                break;
            case sf::Keyboard::Up:
                delay_ = std::max(sf::milliseconds(10), delay_ - sf::milliseconds(10));
                break;
            case sf::Keyboard::Down:
                delay_ = std::min(sf::milliseconds(2000), delay_ + sf::milliseconds(10));
                break;
            case sf::Keyboard::R:
                if (paused_)
                {
                    manualStep_ = true;
                }
                break;
            default:
                break;
            }
        }
    }
}

void SFMLRenderer::draw(const Grid& grid)
{
    window_->clear(sf::Color(12, 12, 16));

    const float size = static_cast<float>(cellSize_ - 1);
    sf::RectangleShape cell(sf::Vector2f(size, size));

    for (std::size_t row = 0; row < grid.getRows(); ++row)
    {
        for (std::size_t col = 0; col < grid.getCols(); ++col)
        {
            cell.setPosition(sf::Vector2f(static_cast<float>(col * cellSize_),
                                          static_cast<float>(row * cellSize_)));
            cell.setFillColor(colorFor(grid.at(row, col).state()));
            window_->draw(cell);
        }
    }

    window_->display();
}

#endif
