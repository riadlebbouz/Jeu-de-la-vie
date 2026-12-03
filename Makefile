CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror
INCLUDES = -Iinclude -Ishared/include

SFML_AVAILABLE = $(shell pkg-config --exists sfml-graphics sfml-window sfml-system && echo yes)
SFML_CFLAGS = $(shell pkg-config --cflags sfml-graphics sfml-window sfml-system 2>/dev/null)
SFML_LIBS = $(shell pkg-config --libs sfml-graphics sfml-window sfml-system 2>/dev/null)

B_SRCS = $(wildcard src/*.cpp)
B_LIB_SRCS = src/Rule.cpp src/Game.cpp src/GridLoader.cpp src/GridWriter.cpp src/Renderer.cpp src/ConsoleRenderer.cpp
SHARED_SRCS = $(wildcard shared/src/*.cpp)
TEST_SHARED_SRCS = $(filter-out shared/src/GameTest.cpp,$(SHARED_SRCS))
TEST_SRCS = $(wildcard tests/*.cpp)
HEADERS = $(wildcard include/*.hpp) $(wildcard shared/include/*.hpp)

.PHONY: all gui test verify clean

all: life-console

life-console: $(B_SRCS) $(SHARED_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(B_SRCS) $(SHARED_SRCS) -o $@

gui: life-gui

life-gui: $(B_SRCS) $(SHARED_SRCS) $(HEADERS)
ifeq ($(SFML_AVAILABLE),yes)
	$(CXX) $(CXXFLAGS) -DWITH_SFML -DDEFAULT_GUI $(INCLUDES) $(SFML_CFLAGS) $(B_SRCS) $(SHARED_SRCS) -o $@ $(SFML_LIBS)
else
	$(error SFML not found: install libsfml-dev (sudo apt install libsfml-dev))
endif

person-b-tests: $(TEST_SRCS) $(B_LIB_SRCS) $(TEST_SHARED_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(TEST_SRCS) $(B_LIB_SRCS) $(TEST_SHARED_SRCS) -o $@

test: person-b-tests life-console
	./person-b-tests
	./life-console --test

verify: person-b-tests life-console
	./verify.sh

clean:
	rm -f life-console person-b-tests
	rm -rf *_out
