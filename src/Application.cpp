#include "Application.hpp"

#include <filesystem>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#ifdef WITH_SFML
#include <SFML/System/Time.hpp>
#include "SFMLRenderer.hpp"
#endif

#include "ConsoleRenderer.hpp"
#include "Game.hpp"
#include "GameTest.hpp"
#include "GridLoader.hpp"
#include "Neighborhood.hpp"
#include "Rule.hpp"

namespace
{
struct Options
{
    bool help = false;
    bool test = false;
#ifdef DEFAULT_GUI
    bool gui = true;
#else
    bool gui = false;
#endif
    bool toroidal = false;
    int maxIterations = 1000;
    int delayMs = 200;
    std::size_t cellSize = 16;
    std::filesystem::path input;
    std::filesystem::path output;
};

void printUsage(const char* program)
{
    std::cout << "Usage: " << program << " <input-file> [options]\n"
              << "Options:\n"
              << "  --console        force console mode\n"
              << "  --gui            graphical mode (default in life-gui)\n"
              << "  --max N          maximum number of iterations (default 1000)\n"
              << "  --iterations N   alias of --max\n"
              << "  -n N             short alias of --max\n"
              << "  --output DIR     console output directory (default <input>_out)\n"
              << "  --delay MS       delay between GUI iterations (default 200)\n"
              << "  --cell-size PX   GUI cell size in pixels (default 16)\n"
              << "  --toroidal       use a toroidal grid\n"
              << "  --test           run unit tests and exit\n"
              << "  --help           show this help\n";
}

std::size_t parseUnsigned(const std::string& value, const std::string& option)
{
    if (value.empty())
    {
        throw std::invalid_argument("invalid numeric value for " + option + ": " + value);
    }
    for (char character : value)
    {
        if (character < '0' || character > '9')
        {
            throw std::invalid_argument("invalid numeric value for " + option + ": " + value);
        }
    }
    try
    {
        return static_cast<std::size_t>(std::stoull(value));
    }
    catch (const std::exception&)
    {
        throw std::invalid_argument("invalid numeric value for " + option + ": " + value);
    }
}

int parsePositiveInt(const std::string& value, const std::string& option, int minimum, int maximum)
{
    const std::size_t parsed = parseUnsigned(value, option);
    if (parsed < static_cast<std::size_t>(minimum) || parsed > static_cast<std::size_t>(maximum))
    {
        throw std::invalid_argument(option + " must be between " + std::to_string(minimum) +
                                    " and " + std::to_string(maximum));
    }
    return static_cast<int>(parsed);
}

std::string nextValue(int argc, char** argv, int& index, const std::string& option)
{
    if (index + 1 >= argc)
    {
        throw std::invalid_argument("missing value for " + option);
    }
    ++index;
    return argv[index];
}

Options parseOptions(int argc, char** argv)
{
    Options options;
    for (int i = 1; i < argc; ++i)
    {
        const std::string argument = argv[i];
        if (argument == "--help")
        {
            options.help = true;
        }
        else if (argument == "--test")
        {
            options.test = true;
        }
        else if (argument == "--gui")
        {
            options.gui = true;
        }
        else if (argument == "--console")
        {
            options.gui = false;
        }
        else if (argument == "--toroidal")
        {
            options.toroidal = true;
        }
        else if (argument == "--max" || argument == "--iterations" || argument == "-n")
        {
            options.maxIterations = parsePositiveInt(nextValue(argc, argv, i, argument), argument, 1,
                                                     std::numeric_limits<int>::max());
        }
        else if (argument == "--delay")
        {
            options.delayMs = parsePositiveInt(nextValue(argc, argv, i, argument), argument, 10, 2000);
        }
        else if (argument == "--cell-size")
        {
            const std::size_t parsed = parseUnsigned(nextValue(argc, argv, i, argument), argument);
            if (parsed < 2 || parsed > 100)
            {
                throw std::invalid_argument("--cell-size must be between 2 and 100 pixels");
            }
            options.cellSize = parsed;
        }
        else if (argument == "--output")
        {
            options.output = nextValue(argc, argv, i, argument);
        }
        else if (!argument.empty() && argument[0] == '-')
        {
            throw std::invalid_argument("unknown option: " + argument);
        }
        else if (options.input.empty())
        {
            options.input = argument;
        }
        else
        {
            throw std::invalid_argument("unexpected argument: " + argument);
        }
    }
    return options;
}
}

int Application::run(int argc, char** argv)
{
    try
    {
        const Options options = parseOptions(argc, argv);

        if (options.help)
        {
            printUsage(argv[0]);
            return 0;
        }

        if (options.test)
        {
            return GameTest::runAllUnitTests(std::cout) ? 0 : 1;
        }

        if (options.input.empty())
        {
            throw std::invalid_argument("an input file is required");
        }

        Grid grid = GridLoader::load(options.input);
        if (options.toroidal)
        {
            grid.setNeighborhood(std::make_unique<ToroidalNeighborhood>());
        }

        Game game(std::move(grid), std::make_unique<ConwayRule>(), options.maxIterations);

#ifndef WITH_SFML
        if (options.gui)
        {
            throw std::runtime_error("graphical mode requires the SFML build");
        }
#endif

#ifdef WITH_SFML
        if (options.gui)
        {
            SFMLRenderer renderer(options.cellSize, sf::milliseconds(options.delayMs));
            game.run(renderer);
            return 0;
        }
#endif

        const std::filesystem::path output = options.output.empty()
            ? std::filesystem::path(options.input.stem().string() + "_out")
            : options.output;

        ConsoleRenderer renderer(output);
        game.run(renderer);
        std::cout << "iterations written to: " << renderer.outputDirectory().string() << '\n';
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
