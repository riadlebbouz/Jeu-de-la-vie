CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror
INCLUDES = -Iinclude

SFML_AVAILABLE = $(shell pkg-config --exists sfml-graphics sfml-window sfml-system && echo yes)
SFML_CFLAGS = $(shell pkg-config --cflags sfml-graphics sfml-window sfml-system 2>/dev/null)
SFML_LIBS = $(shell pkg-config --libs sfml-graphics sfml-window sfml-system 2>/dev/null)

COMMON_SRCS = $(wildcard src/*.cpp)
GUI_SRCS = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.hpp)

.PHONY: all gui test verify clean

ifeq ($(SFML_AVAILABLE),yes)
all: life-console life-gui
else
all: life-console
$(info SFML not found: install libsfml-dev or SFML-devel, then run 'make gui')
endif

life-console: $(COMMON_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(COMMON_SRCS) -o $@

gui: life-gui

life-gui: $(GUI_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -DWITH_SFML -DDEFAULT_GUI $(INCLUDES) $(SFML_CFLAGS) $(GUI_SRCS) -o $@ $(SFML_LIBS)

test: life-console
	./life-console --test

verify: life-console
	./verify.sh

clean:
	rm -f life-console life-gui
	rm -rf *_out
