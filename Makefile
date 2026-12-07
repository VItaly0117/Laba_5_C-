CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -I.
SRC = $(wildcard *.cpp)

lab5: $(SRC) mymath.h
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

run: lab5
	./lab5

clean:
	rm -f lab5
