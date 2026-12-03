CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror
INCLUDES = -Iinclude -Ishared/include

B_SRCS = $(wildcard src/*.cpp)
B_LIB_SRCS = src/Rule.cpp src/Game.cpp src/GridLoader.cpp src/GridWriter.cpp src/Renderer.cpp src/ConsoleRenderer.cpp
SHARED_SRCS = $(wildcard shared/src/*.cpp)
TEST_SHARED_SRCS = $(filter-out shared/src/GameTest.cpp,$(SHARED_SRCS))
TEST_SRCS = $(wildcard tests/*.cpp)
HEADERS = $(wildcard include/*.hpp) $(wildcard shared/include/*.hpp)

.PHONY: all test verify clean

all: life-console

life-console: $(B_SRCS) $(SHARED_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(B_SRCS) $(SHARED_SRCS) -o $@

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
