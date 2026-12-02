CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude

SRC = src/CellState.cpp src/Cell.cpp src/Neighborhood.cpp src/Grid.cpp
OBJ = $(SRC:.cpp=.o)

TESTS = tests/test_cell tests/test_neighborhood tests/test_grid

all: $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

tests/%: tests/%.cpp $(OBJ)
	$(CXX) $(CXXFLAGS) $< $(OBJ) -o $@

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

clean:
	rm -f $(OBJ) $(TESTS)

.PHONY: all test clean