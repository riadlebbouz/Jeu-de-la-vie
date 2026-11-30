#ifndef SFML_RENDERER_HPP
#define SFML_RENDERER_HPP

#ifdef WITH_SFML

#include <cstddef>
#include <memory>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Time.hpp>

#include "Renderer.hpp"

class SFMLRenderer : public Renderer
{
public:
    explicit SFMLRenderer(std::size_t cellSize = 12, sf::Time delay = sf::milliseconds(200));

    void render(const Grid& grid, int iteration) override;
    bool isRunning() const override;
    bool shouldStep() override;

private:
    void handleEvents();
    void draw(const Grid& grid);

    std::size_t cellSize_;
    sf::Time delay_;
    bool paused_;
    bool manualStep_;
    std::unique_ptr<sf::RenderWindow> window_;
};

#endif
#endif
