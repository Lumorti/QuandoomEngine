CXX=g++
FLAGS=-Wall -O3 -fmax-errors=3 -march=native -pipe
SDL := $(shell sdl2-config --cflags)
LIBS=$(SDL)
FILES=$(filter-out src/main.cpp src/genTest.cpp src/mainMin.cpp, $(wildcard src/*.cpp))
ASOBJS=$(FILES:.cpp=.o)
FILESTEST=$(filter-out src/gen.cpp src/main.cpp src/mainMin.cpp, $(wildcard src/*.cpp))
ASOBJSTEST=$(FILESTEST:.cpp=.o)

all: gen run

gen: $(ASOBJS)
	$(CXX) $(FLAGS) -o gen $(ASOBJS)

run: src/main.cpp src/simulator.h
	$(CXX) $(FLAGS) -o run src/main.cpp $(LIBS) -lSDL2 -fopenmp

%.o: %.cpp $(wildcard src/*.h)
	$(CXX) $(FLAGS) -c $< -o $@

# To test the arithmetic, and to play a circuit without graphics so that two can be compared
unit: test/unit.cpp $(filter-out src/gen.o, $(ASOBJS))
	$(CXX) $(FLAGS) -o unit $^

check: test/check.cpp src/simulator.h
	$(CXX) $(FLAGS) -o check test/check.cpp -fopenmp -pthread

clean:
	rm -f src/*.o run gen unit check quandoom.qasm registers.txt


