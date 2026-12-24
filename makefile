CXX=g++
FLAGS=-Wall -O3 -fmax-errors=3 -march=native -pipe
SDL := $(shell sdl2-config --cflags)
LIBS=$(SDL)
HEADERS=$(wildcard src/*.h)

# Everything shared between the two versions, only the settings in globals.cpp differ
FILES=$(filter-out src/main.cpp src/gen.cpp src/globals.cpp src/renderer.cpp, $(wildcard src/*.cpp))
ASOBJS=$(FILES:.cpp=.o)

all: full partial

# For the version in which the circuit also draws the screen
full: gen_full run_full

# For the version in which the circuit only does the game logic, with the screen drawn classically
partial: gen_partial run_partial

gen_%: src/gen.o src/globals_%.o $(ASOBJS)
	$(CXX) $(FLAGS) -o $@ $^

run_full: src/main.cpp src/simulator.h
	$(CXX) $(FLAGS) -o $@ src/main.cpp $(LIBS) -lSDL2 -fopenmp

run_partial: src/main.cpp src/renderer.o src/globals_partial.o $(ASOBJS)
	$(CXX) $(FLAGS) -DPARTIAL -o $@ $^ $(LIBS) -lSDL2 -fopenmp

src/globals_full.o: src/globals.cpp $(HEADERS)
	$(CXX) $(FLAGS) -c $< -o $@

src/globals_partial.o: src/globals.cpp $(HEADERS)
	$(CXX) $(FLAGS) -DPARTIAL -c $< -o $@

src/renderer.o: src/renderer.cpp $(HEADERS)
	$(CXX) $(FLAGS) -c $< -o $@ -fopenmp

%.o: %.cpp $(HEADERS)
	$(CXX) $(FLAGS) -c $< -o $@

# To test the arithmetic, and to play a circuit without a window so that versions can be compared
unit: test/unit.cpp src/globals_full.o $(ASOBJS)
	$(CXX) $(FLAGS) -o $@ $^

check: test/check.cpp src/renderer.o src/globals_partial.o $(ASOBJS)
	$(CXX) $(FLAGS) -o $@ $^ -fopenmp -pthread

clean:
	rm -f src/*.o gen_full gen_partial run_full run_partial unit check quandoom_full.qasm quandoom_partial.qasm

.PHONY: all full partial clean
.SECONDARY:
