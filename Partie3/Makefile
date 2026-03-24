CXX = g++
CXXFLAGS = -std=c++11 -Wall

all: main test1 test2

main: main.cpp Creature.cpp Heros.cpp
	$(CXX) $(CXXFLAGS) -o main main.cpp Creature.cpp Heros.cpp

test1: test1.cpp Creature.cpp
	$(CXX) $(CXXFLAGS) -o test1 test1.cpp Creature.cpp

test2: test2.cpp Creature.cpp
	$(CXX) $(CXXFLAGS) -o test2 test2.cpp Creature.cpp

clean:
	rm -f main test1 test2 *.o

.PHONY: all clean
