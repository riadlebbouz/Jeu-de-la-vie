#ifndef CONSOLE_RENDERER_H
#define CONSOLE_RENDERER_H

#include <filesystem>

#include "Renderer.h"

class ConsoleRenderer : public Renderer
{
public:
    explicit ConsoleRenderer(std::filesystem::path outputDirectory);

    void render(const Grid& grid, int iteration) override;
    bool isRunning() const override;
    const std::filesystem::path& outputDirectory() const;

private:
    std::filesystem::path outputDirectory_;
};

#endif
