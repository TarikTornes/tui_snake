CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude

SRC = src/types.cpp
GAME_SRC = $(SRC) $(addprefix src/, helper.cpp terminal.cpp entity.cpp snake.cpp game.cpp renderer.cpp main.cpp)
HEADERS = $(addprefix include/, types.hpp exceptions.hpp grid.hpp terminal.hpp entity.hpp snake.hpp game.hpp renderer.hpp helper.hpp)

build/snake: $(GAME_SRC) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(GAME_SRC) -o $@

run: build/snake
	./build/snake

test: build/test_types build/test_exception build/test_grid
	./build/test_types
	./build/test_exception
	./build/test_grid

build/test_types: tests/test_types.cpp $(SRC) include/types.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/test_types.cpp $(SRC) -o $@

build/test_exception: tests/test_exception.cpp $(SRC) include/types.hpp include/exceptions.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/test_exception.cpp $(SRC) -o $@

build/test_grid: tests/test_grid.cpp $(SRC) include/types.hpp include/exceptions.hpp include/grid.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/test_grid.cpp $(SRC) -o $@

clean:
	rm -rf build/test_* build/snake

.PHONY: run test clean
