CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
INCLUDES = -Iinclude

SFML_AVAILABLE = $(shell pkg-config --exists sfml-graphics sfml-window sfml-system && echo yes)
SFML_CFLAGS = $(shell pkg-config --cflags sfml-graphics sfml-window sfml-system 2>/dev/null)
SFML_LIBS = $(shell pkg-config --libs sfml-graphics sfml-window sfml-system 2>/dev/null)

MODEL_SRCS = src/CellState.cpp src/Cell.cpp src/Neighborhood.cpp src/Grid.cpp
APP_LIB_SRCS = src/Rule.cpp src/Game.cpp src/GridLoader.cpp src/GridWriter.cpp src/Renderer.cpp src/ConsoleRenderer.cpp
APP_MAIN_SRCS = src/main.cpp src/Application.cpp
CONSOLE_SRCS = $(MODEL_SRCS) $(APP_LIB_SRCS) $(APP_MAIN_SRCS)
GUI_SRCS = $(CONSOLE_SRCS) src/SFMLRenderer.cpp
HEADERS = $(wildcard include/*.h)

TEST_SRCS = tests/test_game.cpp tests/test_io.cpp tests/test_main.cpp tests/test_rule.cpp
MODEL_TESTS = tests/test_cell tests/test_grid tests/test_neighborhood tests/test_gametest

.PHONY: all gui test verify clean

all: life-console

life-console: $(CONSOLE_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(CONSOLE_SRCS) -o $@

gui: life-gui

life-gui: $(GUI_SRCS) $(HEADERS)
ifeq ($(SFML_AVAILABLE),yes)
	$(CXX) $(CXXFLAGS) -DWITH_SFML -DDEFAULT_GUI $(INCLUDES) $(SFML_CFLAGS) $(GUI_SRCS) -o $@ $(SFML_LIBS)
else
	$(error SFML not found: install libsfml-dev (sudo apt install libsfml-dev))
endif

person-b-tests: $(TEST_SRCS) $(MODEL_SRCS) $(APP_LIB_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(TEST_SRCS) $(MODEL_SRCS) $(APP_LIB_SRCS) -o $@

tests/test_gametest: tests/test_gametest.cpp src/GameTest.cpp $(MODEL_SRCS) $(APP_LIB_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< src/GameTest.cpp $(MODEL_SRCS) $(APP_LIB_SRCS) -o $@
	
tests/%: tests/%.cpp $(MODEL_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< $(MODEL_SRCS) -o $@

test: life-console person-b-tests $(MODEL_TESTS)
	@for t in $(MODEL_TESTS); do ./$$t || exit 1; done
	./person-b-tests

verify: life-console person-b-tests $(MODEL_TESTS)
	./verify.sh

clean:
	rm -f life-console life-gui person-b-tests $(MODEL_TESTS)
	rm -rf *_out
