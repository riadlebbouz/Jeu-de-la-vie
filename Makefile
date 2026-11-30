CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude

SRC = src/CellState.cpp src/Cell.cpp src/Neighborhood.cpp src/Grid.cpp
OBJ = $(SRC:.cpp=.o)

all: $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

.PHONY: all clean