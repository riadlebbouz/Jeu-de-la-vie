#include "ConsoleRenderer.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

#include "GridWriter.hpp"

ConsoleRenderer::ConsoleRenderer(std::filesystem::path outputDirectory)
    : outputDirectory_(std::move(outputDirectory))
{
}

void ConsoleRenderer::render(const Grid& grid, int iteration)
{
    std::filesystem::create_directories(outputDirectory_);

    std::ostringstream name;
    name << "iteration_" << std::setw(6) << std::setfill('0') << iteration << ".txt";
    GridWriter::write(grid, outputDirectory_ / name.str());
}

bool ConsoleRenderer::isRunning() const
{
    return true;
}

const std::filesystem::path& ConsoleRenderer::outputDirectory() const
{
    return outputDirectory_;
}
